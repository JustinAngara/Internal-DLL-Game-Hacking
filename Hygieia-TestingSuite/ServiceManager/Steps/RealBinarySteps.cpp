#include "Steps.h"
#include <TlHelp32.h>
#include <thread>
#include <atomic>
#include <chrono>
#include <memory>

// the loader's REAL manual mapper (bypasses SR_ManualMap's hard-coded path)
#include "../../../Hermes-Loader/ManualMap/ManualMap.h"

namespace
{
	std::wstring SelfDir()
	{
		wchar_t p[MAX_PATH]{}; GetModuleFileNameW(nullptr, p, MAX_PATH);
		std::wstring s = p; size_t sl = s.find_last_of(L"\\/");
		return sl == std::wstring::npos ? L"" : s.substr(0, sl + 1);
	}
	bool Exists(const std::wstring& p) { return GetFileAttributesW(p.c_str()) != INVALID_FILE_ATTRIBUTES; }
	std::string Narrow(const std::wstring& w)
	{
		if (w.empty()) return {};
		int n = WideCharToMultiByte(CP_ACP, 0, w.c_str(), (int)w.size(), nullptr, 0, nullptr, nullptr);
		std::string s(n, '\0');
		WideCharToMultiByte(CP_ACP, 0, w.c_str(), (int)w.size(), s.data(), n, nullptr, nullptr);
		return s;
	}
}

std::wstring Steps::Bin::PathNextToSelf(const wchar_t* fileName)
{
	return SelfDir() + fileName;
}

bool Steps::Bin::ValidImage(const std::wstring& path, bool needDll)
{
	if (!Exists(path)) return false;
	HMODULE h = LoadLibraryExW(path.c_str(), nullptr, DONT_RESOLVE_DLL_REFERENCES | LOAD_LIBRARY_AS_IMAGE_RESOURCE);
	if (!h) return false;
	auto base = reinterpret_cast<PBYTE>(reinterpret_cast<ULONG_PTR>(h) & ~static_cast<ULONG_PTR>(0xF));
	auto dos = reinterpret_cast<PIMAGE_DOS_HEADER>(base);
	auto nt  = reinterpret_cast<PIMAGE_NT_HEADERS>(base + dos->e_lfanew);
	bool sig = nt->Signature == IMAGE_NT_SIGNATURE;
	bool x64 = nt->FileHeader.Machine == IMAGE_FILE_MACHINE_AMD64;
	bool dll = (nt->FileHeader.Characteristics & IMAGE_FILE_DLL) != 0;
	FreeLibrary(h);
	return sig && x64 && (needDll == dll);
}

Steps::Bin::AcProc Steps::Bin::LaunchAntiCheat()
{
	AcProc p;
	std::wstring dir = SelfDir();
	std::wstring ac  = dir + L"AntiCheatTester.exe";
	p.outFile        = dir + L"ac_e2e_stdout.txt";
	if (!Exists(ac)) return p;   // ok stays false

	SECURITY_ATTRIBUTES sa{ sizeof(sa), nullptr, TRUE };
	p.stdoutFile = CreateFileW(p.outFile.c_str(), GENERIC_WRITE, FILE_SHARE_READ | FILE_SHARE_WRITE,
		&sa, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, nullptr);

	HANDLE inR = nullptr;
	CreatePipe(&inR, &p.stdinWrite, &sa, 0);
	SetHandleInformation(p.stdinWrite, HANDLE_FLAG_INHERIT, 0);

	STARTUPINFOW si{}; si.cb = sizeof(si);
	si.dwFlags = STARTF_USESTDHANDLES;
	si.hStdOutput = p.stdoutFile; si.hStdError = p.stdoutFile; si.hStdInput = inR;

	p.ok = CreateProcessW(ac.c_str(), nullptr, nullptr, nullptr, TRUE,
		CREATE_NEW_PROCESS_GROUP, nullptr, dir.c_str(), &si, &p.pi) != 0;
	CloseHandle(inR);
	if (!p.ok)
	{
		if (p.stdinWrite) CloseHandle(p.stdinWrite);
		if (p.stdoutFile) CloseHandle(p.stdoutFile);
		p.stdinWrite = p.stdoutFile = nullptr;
	}
	return p;
}

void Steps::Bin::Feed(AcProc& p)
{
	if (!p.stdinWrite) return;
	const char* nl = "\r\n\r\n"; DWORD w = 0;
	WriteFile(p.stdinWrite, nl, 4, &w, nullptr);
}

std::string Steps::Bin::ReadOutput(const AcProc& p)
{
	std::string s;
	HANDLE h = CreateFileW(p.outFile.c_str(), GENERIC_READ, FILE_SHARE_READ | FILE_SHARE_WRITE, nullptr,
		OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, nullptr);
	if (h == INVALID_HANDLE_VALUE) return s;
	char b[8192]; DWORD g = 0;
	while (ReadFile(h, b, sizeof(b), &g, nullptr) && g) s.append(b, g);
	CloseHandle(h);
	return s;
}

bool Steps::Bin::Alive(const AcProc& p)
{
	DWORD code = 0;
	return p.ok && GetExitCodeProcess(p.pi.hProcess, &code) && code == STILL_ACTIVE;
}

int Steps::Bin::CountByName(const wchar_t* image)
{
	HANDLE snap = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);
	if (snap == INVALID_HANDLE_VALUE) return 0;
	PROCESSENTRY32W pe{}; pe.dwSize = sizeof(pe); int c = 0;
	if (Process32FirstW(snap, &pe))
		do { if (_wcsicmp(pe.szExeFile, image) == 0) ++c; } while (Process32NextW(snap, &pe));
	CloseHandle(snap);
	return c;
}

void Steps::Bin::Teardown(AcProc& p)
{
	if (p.ok)
	{
		TerminateProcess(p.pi.hProcess, 0);
		WaitForSingleObject(p.pi.hProcess, 3000);
		CloseHandle(p.pi.hThread);
		CloseHandle(p.pi.hProcess);
	}
	if (p.stdinWrite) CloseHandle(p.stdinWrite);
	if (p.stdoutFile) CloseHandle(p.stdoutFile);
	p.stdinWrite = p.stdoutFile = nullptr;

	// the anti-cheat spawns a child copy of itself as its debugger -- clean it up
	HANDLE snap = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);
	if (snap != INVALID_HANDLE_VALUE)
	{
		PROCESSENTRY32W pe{}; pe.dwSize = sizeof(pe);
		if (Process32FirstW(snap, &pe))
			do {
				if (_wcsicmp(pe.szExeFile, L"AntiCheatTester.exe") == 0)
				{
					HANDLE h = OpenProcess(PROCESS_TERMINATE, FALSE, pe.th32ProcessID);
					if (h) { TerminateProcess(h, 0); CloseHandle(h); }
				}
			} while (Process32NextW(snap, &pe));
		CloseHandle(snap);
	}
}

// The actual journey. Runs on a worker thread (see RunLoaderInjection) because a
// loader method such as SetWindowsHookEx issues a cross-process SendMessage that
// can block indefinitely if the target's UI thread is wedged.
static Steps::Bin::LoaderRun RunLoaderInjectionImpl(int method)
{
	using namespace Steps::Bin;
	LoaderRun r;

	AcProc ac = LaunchAntiCheat();
	if (!ac.ok) return r;        // launched stays false
	r.launched = true;

	// let the anti-cheat spin up, then make sure its modules (kernel32/user32) are
	// present so the loader's export resolver can find LoadLibraryW/CallNextHookEx.
	for (int i = 0; i < 5; ++i) { Feed(ac); Sleep(400); }
	Steps::Process::WaitUntilModulesReady(ac.pi.dwProcessId, 3000);

	const std::wstring dll = Steps::Injection::DllPathNextToSelf();

	if (method == Steps::Loader::ManualMap)
	{
		// the loader's own manual mapper, pointed at OUR dll (not its hard-coded path)
		r.status = ManualMap(ac.pi.hProcess, Narrow(dll).c_str()) ? 0 : 1;
	}
	else
	{
		r.status = Steps::Loader::Inject(ac.pi.hProcess, dll,
			static_cast<Steps::Loader::Method>(method), nullptr);
	}

	// manual mapping deliberately does NOT link the module into the PEB, so only
	// poll the module list for the LoadLibrary-based methods.
	if (method != Steps::Loader::ManualMap)
	{
		for (int i = 0; i < 12 && !r.mapped; ++i)
		{
			r.mapped = Steps::Process::HasModule(ac.pi.dwProcessId, L"ProcessHooker.dll");
			Feed(ac); Sleep(400);
		}
	}

	for (int i = 0; i < 6; ++i) { Feed(ac); Sleep(400); }   // let the cheat's payload thread run
	const std::string out = ReadOutput(ac);
	// The injected cheat's CounterStrikeThread prints "bang" via std::cout. This is
	// best-effort evidence only: the DLL's C++ stream buffer may not flush before we
	// read, so a mapped module is the authoritative proof the cheat was delivered.
	r.payloadRan = out.find("bang") != std::string::npos;
	r.survived   = Alive(ac);

	Teardown(ac);
	return r;
}

// Kill every AntiCheatTester.exe (used as a watchdog unblock -- a dead target makes
// any pending cross-process SendMessage in the loader return at once).
static void KillAllAntiCheat()
{
	HANDLE snap = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);
	if (snap == INVALID_HANDLE_VALUE) return;
	PROCESSENTRY32W pe{}; pe.dwSize = sizeof(pe);
	if (Process32FirstW(snap, &pe))
		do {
			if (_wcsicmp(pe.szExeFile, L"AntiCheatTester.exe") == 0)
			{
				HANDLE h = OpenProcess(PROCESS_TERMINATE, FALSE, pe.th32ProcessID);
				if (h) { TerminateProcess(h, 0); CloseHandle(h); }
			}
		} while (Process32NextW(snap, &pe));
	CloseHandle(snap);
}

// Sentinel status for a method whose worker never returned within the cap.
static constexpr DWORD SR_WATCHDOG_TIMEOUT = 0xDEAD0001;

Steps::Bin::LoaderRun Steps::Bin::RunLoaderInjection(int method)
{
	// Run the journey on a worker so a blocking loader method cannot wedge the suite.
	// Legit methods finish in ~15-20s (the loader's own remote timeout is 5s); on
	// overrun try killing the AC to unblock, and if the worker is stuck in an
	// un-interruptible loop, abandon (detach) it and report a watchdog timeout.
	constexpr DWORD kCapMs   = 25000;
	constexpr DWORD kGraceMs = 4000;

	auto shared = std::make_shared<LoaderRun>();
	auto done   = std::make_shared<std::atomic<bool>>(false);
	const DWORD start = GetTickCount();

	std::thread worker([method, shared, done]
	{
		*shared = RunLoaderInjectionImpl(method);
		done->store(true);
	});

	while (!done->load() && GetTickCount() - start < kCapMs)
		std::this_thread::sleep_for(std::chrono::milliseconds(100));

	if (!done->load())
	{
		KillAllAntiCheat();   // try to unblock a wedged cross-process call
		const DWORD g = GetTickCount();
		while (!done->load() && GetTickCount() - g < kGraceMs)
			std::this_thread::sleep_for(std::chrono::milliseconds(100));
	}

	if (done->load())
	{
		worker.join();
		return *shared;
	}

	// still stuck: leak the worker (it dies with the process) and report a timeout.
	worker.detach();
	LoaderRun out;
	out.launched = true;
	out.status   = SR_WATCHDOG_TIMEOUT;
	return out;
}

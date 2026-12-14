#include "RealBinarySteps.h"
#include <TlHelp32.h>

namespace
{
	std::wstring SelfDir()
	{
		wchar_t p[MAX_PATH]{}; GetModuleFileNameW(nullptr, p, MAX_PATH);
		std::wstring s = p; size_t sl = s.find_last_of(L"\\/");
		return sl == std::wstring::npos ? L"" : s.substr(0, sl + 1);
	}
	bool Exists(const std::wstring& p) { return GetFileAttributesW(p.c_str()) != INVALID_FILE_ATTRIBUTES; }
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

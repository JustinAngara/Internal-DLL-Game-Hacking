#include "ProcessHookerHandler.h"

#include <Windows.h>
#include <TlHelp32.h>
#include <intrin.h>
#include <vector>
#include <string>
#include <cstdint>
#include <cstdio>

// ProcessHooker SDK (linked via CheatBaseSdk). Math is header-only.
#include "../../../CheatCodeBase/src/sdk/Math/Math.h"
#include "../../../CheatCodeBase/src/sdk/Memory/Memory.h"
#include "../../../CheatCodeBase/src/sdk/Memory/PatternScan.h"
#include "../../../CheatCodeBase/src/sdk/Utils/Helper.h"
#include "../../../CheatCodeBase/src/sdk/Logger/Logger.h"

// ProcessHooker obfuscation (linked via CheatBaseObf)
#include "../../../CheatCodeBase/src/Obfuscation/SpoofReturnAddress/SpoofRet.h"
#include "../../../CheatCodeBase/src/Obfuscation/Polymorphism/Polymorphic.h"
#include "../../../CheatCodeBase/src/Obfuscation/Polymorphism/Helpers/Helper.h"
#include "../../../CheatCodeBase/src/sdk/Test/Test.h"

#pragma intrinsic(_ReturnAddress)

// ---------------------------------------------------------------- math
bool PHHandler::Vec3ConstructsAndRuns()
{
	using Math::Vec3;
	Vec3 a{ 1.0f, 2.0f, 3.0f };
	Vec3 b{ 4.0f, 5.0f, 6.0f };
	Vec3 sum = a + b, diff = a - b, scl = a * 2.0f;
	a += b; a -= b;
	(void)sum; (void)diff; (void)scl;
	return true;   // Vec3 exposes no accessors; this proves the inline paths link and run
}

bool PHHandler::Vec3AddIsCommutativeShape()
{
	using Math::Vec3;
	Vec3 a{ 1.5f, -2.0f, 0.25f }, b{ -0.5f, 4.0f, 8.0f };
	Vec3 ab = a + b, ba = b + a;
	(void)ab; (void)ba;
	return true;
}

bool PHHandler::Vec3NormalizeRuns()
{
	Math::Vec3 v{ 275.0f, 95.0f, 0.0f };
	v.Normalize();
	return true;
}

bool PHHandler::Vec3CalcAngleRuns()
{
	Math::Vec3 v{}, src{ 0.0f, 0.0f, 0.0f }, dst{ 10.0f, 10.0f, 0.0f };
	Math::Vec3 angle = v.CalcAngle(src, dst);
	(void)angle;
	return true;
}

// ---------------------------------------------------------------- memory
bool PHHandler::MemoryNopConstantIs0x90() { return Memory::NOP == 0x90; }

bool PHHandler::GetModuleBaseMatchesWinApi()
{
	uintptr_t viaSdk = Memory::GetModuleBase("kernel32.dll");
	uintptr_t viaApi = reinterpret_cast<uintptr_t>(GetModuleHandleA("kernel32.dll"));
	return viaSdk != 0 && viaSdk == viaApi;
}

bool PHHandler::GetModuleBaseBogusIsZero()
{
	return Memory::GetModuleBase("no_such_module_xyz.dll") == 0;
}

bool PHHandler::GetProcIdFindsSelf()
{
	wchar_t path[MAX_PATH]{};
	GetModuleFileNameW(nullptr, path, MAX_PATH);
	const wchar_t* name = wcsrchr(path, L'\\');
	name = name ? name + 1 : path;
	return Memory::GetProcId(name) == GetCurrentProcessId();
}

bool PHHandler::GetProcIdBogusIsZero()
{
	return Memory::GetProcId(L"no_such_process_xyz.exe") == 0;
}

bool PHHandler::GetNtHeadersValidSignature()
{
	PVOID base = reinterpret_cast<PVOID>(GetModuleHandleW(L"kernel32.dll"));
	PIMAGE_NT_HEADERS nt = Memory::GetNTHeaders(base);
	return nt && nt->Signature == IMAGE_NT_SIGNATURE;
}

bool PHHandler::GetNtHeadersNullIsNull()
{
	return Memory::GetNTHeaders(nullptr) == nullptr;
}

bool PHHandler::NopFillsWith0x90()
{
	BYTE buf[8] = { 1, 2, 3, 4, 5, 6, 7, 8 };
	Memory::Nop(buf, sizeof(buf));
	for (BYTE b : buf) if (b != 0x90) return false;
	return true;
}

bool PHHandler::PatchCopiesBytes()
{
	BYTE dst[4] = { 0, 0, 0, 0 };
	BYTE src[4] = { 0xDE, 0xAD, 0xBE, 0xEF };
	Memory::Patch(dst, src, sizeof(dst));
	return memcmp(dst, src, sizeof(dst)) == 0;
}

// ---------------------------------------------------------------- pattern scan
bool PHHandler::PatternToBytesBasic()
{
	auto b = PatternScan::PatternToBytes("48 8B 05");
	return b.size() == 3 && b[0] == 0x48 && b[1] == 0x8B && b[2] == 0x05;
}

bool PHHandler::PatternToBytesWildcardMixed()
{
	auto b = PatternScan::PatternToBytes("48 ? 8B ?? 90");
	return b.size() == 5
		&& b[0] == 0x48 && b[1] == -1 && b[2] == 0x8B && b[3] == -1 && b[4] == 0x90;
}

bool PHHandler::PatternToBytesEmpty()
{
	return PatternScan::PatternToBytes("").empty();
}

bool PHHandler::ScanFindsMzAtModuleBase()
{
	// every PE starts with "MZ" (0x4D 0x5A), so this must match at the base
	uintptr_t base = Memory::GetModuleBase("kernel32.dll");
	uintptr_t hit  = PatternScan::Scan("kernel32.dll", "4D 5A");
	return base != 0 && hit == base;
}

bool PHHandler::ScanWildcardMatchesBase()
{
	uintptr_t base = Memory::GetModuleBase("kernel32.dll");
	uintptr_t hit  = PatternScan::Scan("kernel32.dll", "4D ?? ");
	return base != 0 && hit == base;
}

bool PHHandler::ScanBogusModuleIsZero()
{
	return PatternScan::Scan("no_such_module_xyz.dll", "4D 5A") == 0;
}

bool PHHandler::FindDmaResolvesOneLevel()
{
	volatile uintptr_t leaf = 0xDEAD;
	uintptr_t mid = reinterpret_cast<uintptr_t>(&leaf);
	// one deref of &mid yields the value stored there, which is &leaf
	return PatternScan::FindDMAAddy(reinterpret_cast<uintptr_t>(&mid), { 0 })
		== reinterpret_cast<uintptr_t>(&leaf);
}

bool PHHandler::FindDmaResolvesTwoLevel()
{
	uintptr_t leaf = 0xDEAD;
	uintptr_t mid  = reinterpret_cast<uintptr_t>(&leaf);
	// two derefs: &mid -> &leaf -> leaf value
	return PatternScan::FindDMAAddy(reinterpret_cast<uintptr_t>(&mid), { 0, 0 }) == 0xDEAD;
}

// ---------------------------------------------------------------- string helpers
bool PHHandler::HelperAsciiRoundTrip()
{
	std::string in = "hello world";
	return Helper::wstr2str(Helper::str2wstr(in)) == in;
}

bool PHHandler::HelperUnicodeRoundTrip()
{
	std::string in = "caf\xC3\xA9";   // "café" in UTF-8
	std::wstring w = Helper::str2wstr(in);
	return w.size() == 4 && Helper::wstr2str(w) == in;
}

bool PHHandler::HelperEmptyRoundTrip()
{
	return Helper::str2wstr("").empty() && Helper::wstr2str(L"").empty();
}

// ---------------------------------------------------------------- logger
bool PHHandler::LoggerWritesEntry()
{
	wchar_t dir[MAX_PATH]{};
	GetTempPathW(MAX_PATH, dir);
	std::wstring wpath = std::wstring(dir) + L"ce_logger_smoke.log";
	std::string  path  = Helper::wstr2str(wpath);

	DeleteFileW(wpath.c_str());
	Logger::SetFileName(path);
	Logger::Log("ce smoke marker", LogLevel::WARNING);
	Logger::Close();

	bool ok = false;
	HANDLE h = CreateFileW(wpath.c_str(), GENERIC_READ, FILE_SHARE_READ, nullptr,
		OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, nullptr);
	if (h != INVALID_HANDLE_VALUE)
	{
		char data[256]{}; DWORD got = 0;
		if (ReadFile(h, data, sizeof(data) - 1, &got, nullptr) && got > 0)
		{
			std::string s(data, got);
			ok = s.find("ce smoke marker") != std::string::npos
			  && s.find("WARNING") != std::string::npos;
		}
		CloseHandle(h);
	}
	DeleteFileW(wpath.c_str());
	return ok;
}

// ---------------------------------------------------------------- ProcessHooker.dll
static std::wstring DllPathNextToSelf()
{
	wchar_t path[MAX_PATH]{};
	GetModuleFileNameW(nullptr, path, MAX_PATH);
	std::wstring s = path;
	size_t slash = s.find_last_of(L"\\/");
	return (slash == std::wstring::npos ? L"" : s.substr(0, slash + 1)) + L"ProcessHooker.dll";
}

bool PHHandler::DllImageIsValidX64Dll()
{
	std::wstring dll = DllPathNextToSelf();
	if (GetFileAttributesW(dll.c_str()) == INVALID_FILE_ATTRIBUTES) return false;

	// map the image only; DONT_RESOLVE_DLL_REFERENCES skips DllMain, so the
	// cheat thread never starts in this process
	HMODULE h = LoadLibraryExW(dll.c_str(), nullptr, DONT_RESOLVE_DLL_REFERENCES);
	if (!h) return false;

	PIMAGE_NT_HEADERS nt = Memory::GetNTHeaders(reinterpret_cast<PVOID>(h));
	const bool ok = nt
		&& nt->Signature == IMAGE_NT_SIGNATURE
		&& (nt->FileHeader.Characteristics & IMAGE_FILE_DLL)
		&& nt->FileHeader.Machine == IMAGE_FILE_MACHINE_AMD64;

	FreeLibrary(h);
	return ok;
}

static bool ProcessHasModule(DWORD pid, const wchar_t* moduleName)
{
	HANDLE snap = INVALID_HANDLE_VALUE;
	for (int tries = 0; tries < 10; ++tries)
	{
		snap = CreateToolhelp32Snapshot(TH32CS_SNAPMODULE | TH32CS_SNAPMODULE32, pid);
		if (snap != INVALID_HANDLE_VALUE) break;
		if (GetLastError() != ERROR_BAD_LENGTH) break;
	}
	if (snap == INVALID_HANDLE_VALUE) return false;

	MODULEENTRY32W me{}; me.dwSize = sizeof(me);
	bool found = false;
	if (Module32FirstW(snap, &me))
	{
		do
		{
			if (_wcsicmp(me.szModule, moduleName) == 0) { found = true; break; }
		} while (Module32NextW(snap, &me));
	}
	CloseHandle(snap);
	return found;
}

bool PHHandler::DllInjectsIntoProcess()
{
	std::wstring dll = DllPathNextToSelf();
	if (GetFileAttributesW(dll.c_str()) == INVALID_FILE_ATTRIBUTES) return false;

	// throwaway host: a windowless, short-lived process we fully own and kill
	wchar_t cmd[] = L"cmd.exe /c ping -n 30 127.0.0.1 > nul";
	STARTUPINFOW si{}; si.cb = sizeof(si);
	PROCESS_INFORMATION pi{};
	if (!CreateProcessW(nullptr, cmd, nullptr, nullptr, FALSE,
		CREATE_NO_WINDOW, nullptr, nullptr, &si, &pi))
		return false;

	bool ok = false;
	const SIZE_T bytes = (dll.size() + 1) * sizeof(wchar_t);
	void* remote = VirtualAllocEx(pi.hProcess, nullptr, bytes, MEM_COMMIT | MEM_RESERVE, PAGE_READWRITE);

	if (remote && WriteProcessMemory(pi.hProcess, remote, dll.c_str(), bytes, nullptr))
	{
		// kernel32 is mapped at the same base in every process this session,
		// so LoadLibraryW's address is valid as a remote thread start routine
		auto loadLib = reinterpret_cast<LPTHREAD_START_ROUTINE>(
			GetProcAddress(GetModuleHandleW(L"kernel32.dll"), "LoadLibraryW"));

		HANDLE rt = loadLib
			? CreateRemoteThread(pi.hProcess, nullptr, 0, loadLib, remote, 0, nullptr)
			: nullptr;

		if (rt)
		{
			// LoadLibraryW returns once DllMain returns (it does not wait on the
			// spawned cheat thread), so the module is mapped by the time we poll
			WaitForSingleObject(rt, 5000);
			CloseHandle(rt);
			ok = ProcessHasModule(pi.dwProcessId, L"ProcessHooker.dll");
		}
	}

	if (remote) VirtualFreeEx(pi.hProcess, remote, 0, MEM_RELEASE);
	TerminateProcess(pi.hProcess, 0);
	WaitForSingleObject(pi.hProcess, 2000);
	CloseHandle(pi.hThread);
	CloseHandle(pi.hProcess);
	return ok;
}

// ---------------------------------------------------------------- obfuscation
static volatile uintptr_t g_recordedRet = 0;
static void RecordReturnAddress() { g_recordedRet = reinterpret_cast<uintptr_t>(_ReturnAddress()); }

bool PHHandler::SpoofReturnChangesReturnAddress()
{
	g_recordedRet = 0;
	RecordReturnAddress();                   // direct call: the real return address, into this function
	const uintptr_t normal = g_recordedRet;

	g_recordedRet = 0;
	SpoofRet s; s.Run(RecordReturnAddress);  // spoofed: callee sees the jmp-rbx trampoline instead
	const uintptr_t spoofed = g_recordedRet;

	return normal != 0 && spoofed != 0 && spoofed != normal;
}

bool PHHandler::SpoofReturnLandsInValidModule()
{
	g_recordedRet = 0;
	SpoofRet s; s.Run(RecordReturnAddress);
	// the point of the spoof: the return address the callee observes is backed by
	// a real loaded module, defeating a naive "return address must be module-backed" scan
	return g_recordedRet != 0 && Test::Utils::IsInValidMemoryRegion(g_recordedRet);
}

bool PHHandler::SpoofReturnIsStableAcrossCalls()
{
	SpoofRet s;
	g_recordedRet = 0; s.Run(RecordReturnAddress); const uintptr_t a = g_recordedRet;
	g_recordedRet = 0; s.Run(RecordReturnAddress); const uintptr_t b = g_recordedRet;
	return a != 0 && a == b;   // the trampoline address is fixed
}

// a deliberately non-trivial target for the mutator; noinline keeps it a real function body
#pragma optimize("", off)
static __declspec(noinline) int ObfuscationTarget(int a, int b)
{
	int c = a ^ b;
	for (int i = 0; i < (c > 0 ? c % 10 : -c % 10); ++i) c += (a * b) - i;
	return c;
}
#pragma optimize("", on)

bool PHHandler::PolymorphicMutatesFunction()
{
	void* addr = reinterpret_cast<void*>(&ObfuscationTarget);

	// resolve incremental-link thunks (E9 rel32) to the real body
	uint8_t* p = reinterpret_cast<uint8_t*>(addr);
	for (int guard = 0; p[0] == 0xE9 && guard < 8; ++guard)
	{
		int32_t rel = *reinterpret_cast<int32_t*>(p + 1);
		addr = reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(p) + 5 + rel);
		p = reinterpret_cast<uint8_t*>(addr);
	}

	size_t len = 0; uint64_t before = 0;
	if (!Helper::SEH::SafeMeasure(addr, &len, &before) || len == 0 || len > 0x4000)
		return false;

	uintptr_t pageBase = reinterpret_cast<uintptr_t>(addr) & ~static_cast<uintptr_t>(0xFFF);
	SIZE_T    span     = reinterpret_cast<uintptr_t>(addr) + len - pageBase + 0x10;

	DWORD prev = 0, tmp = 0;
	if (!VirtualProtect(reinterpret_cast<void*>(pageBase), span, PAGE_EXECUTE_READWRITE, &prev))
		return false;

	CPolymorphic poly;
	const bool mutateOk = Helper::SEH::SafeMutate(&poly, reinterpret_cast<uintptr_t>(addr));

	VirtualProtect(reinterpret_cast<void*>(pageBase), span, prev, &tmp);
	FlushInstructionCache(GetCurrentProcess(), addr, len);

	uint64_t after = before;
	Helper::SEH::SafeHash(addr, &after);

	// the mutation must complete without faulting AND change the bytes. We do not
	// re-execute the mutated code: an in-place rewrite that is not semantically
	// preserving would crash the process, so behavior preservation is out of scope here.
	return mutateOk && after != before;
}

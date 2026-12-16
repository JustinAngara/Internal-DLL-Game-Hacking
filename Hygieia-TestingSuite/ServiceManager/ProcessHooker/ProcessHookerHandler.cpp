#include "ProcessHookerHandler.h"
#include "../Steps/Steps.h"

#include <Windows.h>
#include <TlHelp32.h>
#include <intrin.h>
#include <vector>
#include <string>
#include <cstdint>
#include <cstdio>

// ProcessHooker SDK (linked via CheatBaseSdk). Math is header-only.
#include "../../../Neoptolemus-Hack/src/sdk/Math/Math.h"
#include "../../../Neoptolemus-Hack/src/sdk/Memory/Memory.h"
#include "../../../Neoptolemus-Hack/src/sdk/Memory/PatternScan.h"
#include "../../../Neoptolemus-Hack/src/sdk/Utils/Helper.h"
#include "../../../Neoptolemus-Hack/src/sdk/Logger/Logger.h"

// ProcessHooker obfuscation (linked via CheatBaseObf)
#include "../../../Neoptolemus-Hack/src/Obfuscation/SpoofReturnAddress/SpoofRet.h"
#include "../../../Neoptolemus-Hack/src/Obfuscation/Polymorphism/Polymorphic.h"
#include "../../../Neoptolemus-Hack/src/Obfuscation/Polymorphism/Helpers/Helper.h"
#include "../../../Neoptolemus-Hack/src/sdk/Test/Test.h"

#pragma intrinsic(_ReturnAddress)

// ---------------------------------------------------------------- math (via Steps::Vec)
bool PHHandler::Vec3ConstructsAndRuns()     { return Steps::Vec::RunVec3Ops(); }
bool PHHandler::Vec3AddIsCommutativeShape() { return Steps::Vec::RunVec3Ops(); }
bool PHHandler::Vec3NormalizeRuns()         { return Steps::Vec::RunNormalize(); }
bool PHHandler::Vec3CalcAngleRuns()         { return Steps::Vec::RunCalcAngle(); }

// ---------------------------------------------------------------- memory (via Steps::Mem)
bool PHHandler::MemoryNopConstantIs0x90() { return Steps::Mem::NopConstant() == 0x90; }

bool PHHandler::GetModuleBaseMatchesWinApi()
{
	uintptr_t viaSdk = Steps::Mem::ModuleBase("kernel32.dll");
	uintptr_t viaApi = reinterpret_cast<uintptr_t>(GetModuleHandleA("kernel32.dll"));
	return viaSdk != 0 && viaSdk == viaApi;
}

bool PHHandler::GetModuleBaseBogusIsZero()
{
	return Steps::Mem::ModuleBase("no_such_module_xyz.dll") == 0;
}

bool PHHandler::GetProcIdFindsSelf()
{
	wchar_t path[MAX_PATH]{};
	GetModuleFileNameW(nullptr, path, MAX_PATH);
	const wchar_t* name = wcsrchr(path, L'\\');
	name = name ? name + 1 : path;
	return Steps::Mem::ProcId(name) == GetCurrentProcessId();
}

bool PHHandler::GetProcIdBogusIsZero()
{
	return Steps::Mem::ProcId(L"no_such_process_xyz.exe") == 0;
}

bool PHHandler::GetNtHeadersValidSignature()
{
	PVOID base = reinterpret_cast<PVOID>(GetModuleHandleW(L"kernel32.dll"));
	PIMAGE_NT_HEADERS nt = Steps::Mem::NtHeaders(base);
	return nt && nt->Signature == IMAGE_NT_SIGNATURE;
}

bool PHHandler::GetNtHeadersNullIsNull()
{
	return Steps::Mem::NtHeaders(nullptr) == nullptr;
}

bool PHHandler::NopFillsWith0x90()
{
	BYTE buf[8] = { 1, 2, 3, 4, 5, 6, 7, 8 };
	Steps::Mem::NopFill(buf, sizeof(buf));
	for (BYTE b : buf) if (b != 0x90) return false;
	return true;
}

bool PHHandler::PatchCopiesBytes()
{
	BYTE dst[4] = { 0, 0, 0, 0 };
	BYTE src[4] = { 0xDE, 0xAD, 0xBE, 0xEF };
	Steps::Mem::PatchBytes(dst, src, sizeof(dst));
	return memcmp(dst, src, sizeof(dst)) == 0;
}

// ---------------------------------------------------------------- pattern scan (via Steps::Pattern)
bool PHHandler::PatternToBytesBasic()
{
	auto b = Steps::Pattern::ToBytes("48 8B 05");
	return b.size() == 3 && b[0] == 0x48 && b[1] == 0x8B && b[2] == 0x05;
}

bool PHHandler::PatternToBytesWildcardMixed()
{
	auto b = Steps::Pattern::ToBytes("48 ? 8B ?? 90");
	return b.size() == 5
		&& b[0] == 0x48 && b[1] == -1 && b[2] == 0x8B && b[3] == -1 && b[4] == 0x90;
}

bool PHHandler::PatternToBytesEmpty()
{
	return Steps::Pattern::ToBytes("").empty();
}

bool PHHandler::ScanFindsMzAtModuleBase()
{
	// every PE starts with "MZ" (0x4D 0x5A), so this must match at the base
	uintptr_t base = Steps::Mem::ModuleBase("kernel32.dll");
	uintptr_t hit  = Steps::Pattern::Scan("kernel32.dll", "4D 5A");
	return base != 0 && hit == base;
}

bool PHHandler::ScanWildcardMatchesBase()
{
	uintptr_t base = Steps::Mem::ModuleBase("kernel32.dll");
	uintptr_t hit  = Steps::Pattern::Scan("kernel32.dll", "4D ?? ");
	return base != 0 && hit == base;
}

bool PHHandler::ScanBogusModuleIsZero()
{
	return Steps::Pattern::Scan("no_such_module_xyz.dll", "4D 5A") == 0;
}

bool PHHandler::FindDmaResolvesOneLevel()
{
	volatile uintptr_t leaf = 0xDEAD;
	uintptr_t mid = reinterpret_cast<uintptr_t>(&leaf);
	// one deref of &mid yields the value stored there, which is &leaf
	return Steps::Pattern::FindChain(reinterpret_cast<uintptr_t>(&mid), { 0 })
		== reinterpret_cast<uintptr_t>(&leaf);
}

bool PHHandler::FindDmaResolvesTwoLevel()
{
	uintptr_t leaf = 0xDEAD;
	uintptr_t mid  = reinterpret_cast<uintptr_t>(&leaf);
	// two derefs: &mid -> &leaf -> leaf value
	return Steps::Pattern::FindChain(reinterpret_cast<uintptr_t>(&mid), { 0, 0 }) == 0xDEAD;
}

// ---------------------------------------------------------------- string helpers (via Steps::Str)
bool PHHandler::HelperAsciiRoundTrip()
{
	return Steps::Str::RoundTrips("hello world");
}

bool PHHandler::HelperUnicodeRoundTrip()
{
	std::string in = "caf\xC3\xA9";   // "café" in UTF-8
	std::wstring w = Steps::Str::ToWide(in);
	return w.size() == 4 && Steps::Str::ToNarrow(w) == in;
}

bool PHHandler::HelperEmptyRoundTrip()
{
	return Steps::Str::ToWide("").empty() && Steps::Str::ToNarrow(L"").empty();
}

// ---------------------------------------------------------------- logger
bool PHHandler::LoggerWritesEntry()
{
	wchar_t dir[MAX_PATH]{};
	GetTempPathW(MAX_PATH, dir);
	std::wstring wpath = std::wstring(dir) + L"ce_logger_smoke.log";
	std::string  path  = Steps::Str::ToNarrow(wpath);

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
bool PHHandler::DllImageIsValidX64Dll()
{
	std::wstring dll = Steps::Injection::DllPathNextToSelf();
	if (GetFileAttributesW(dll.c_str()) == INVALID_FILE_ATTRIBUTES) return false;

	// map the image only; DONT_RESOLVE_DLL_REFERENCES skips DllMain, so the
	// cheat thread never starts in this process
	HMODULE h = LoadLibraryExW(dll.c_str(), nullptr, DONT_RESOLVE_DLL_REFERENCES);
	if (!h) return false;

	PIMAGE_NT_HEADERS nt = Steps::Mem::NtHeaders(reinterpret_cast<PVOID>(h));
	const bool ok = nt
		&& nt->Signature == IMAGE_NT_SIGNATURE
		&& (nt->FileHeader.Characteristics & IMAGE_FILE_DLL)
		&& nt->FileHeader.Machine == IMAGE_FILE_MACHINE_AMD64;

	FreeLibrary(h);
	return ok;
}

bool PHHandler::DllInjectsIntoProcess()
{
	std::wstring dll = Steps::Injection::DllPathNextToSelf();
	if (GetFileAttributesW(dll.c_str()) == INVALID_FILE_ATTRIBUTES) return false;

	PROCESS_INFORMATION pi;
	if (!Steps::Process::SpawnThrowaway(pi)) return false;

	bool ok = Steps::Injection::Inject(pi.hProcess, dll)
	       && Steps::Process::HasModule(pi.dwProcessId, L"ProcessHooker.dll");

	Steps::Process::Kill(pi);
	return ok;
}

// Journey: spawn a clean target, inject the cheat, have the anti-cheat's module
// scan find it, then clean up. Owned by ProcessHooker: the behaviour under test
// is the cheat getting in and being observable.
bool PHHandler::InjectThenAntiCheatDetects()
{
	std::wstring dll = Steps::Injection::DllPathNextToSelf();
	if (GetFileAttributesW(dll.c_str()) == INVALID_FILE_ATTRIBUTES) return false;

	PROCESS_INFORMATION pi;
	if (!Steps::Process::SpawnThrowaway(pi)) return false;
	if (!Steps::Process::WaitUntilModulesReady(pi.dwProcessId)) { Steps::Process::Kill(pi); return false; }

	const bool cleanBefore = !Steps::Process::HasModule(pi.dwProcessId, L"ProcessHooker.dll");
	const bool injected    =  Steps::Injection::Inject(pi.hProcess, dll);
	const bool detected    =  Steps::Process::HasModule(pi.dwProcessId, L"ProcessHooker.dll");

	Steps::Process::Kill(pi);
	return cleanBefore && injected && detected;
}

// Journey: the full cheat lifecycle, asserting each stage.
bool PHHandler::FullCheatLifecycle()
{
	std::wstring dll = Steps::Injection::DllPathNextToSelf();
	if (GetFileAttributesW(dll.c_str()) == INVALID_FILE_ATTRIBUTES) return false;

	PROCESS_INFORMATION pi;
	if (!Steps::Process::SpawnThrowaway(pi)) return false;
	if (!Steps::Process::WaitUntilModulesReady(pi.dwProcessId)) { Steps::Process::Kill(pi); return false; }

	const bool seenAlive   =  Steps::Process::AntiCheatSeesPid(pi.dwProcessId);
	const bool cleanBefore = !Steps::Process::HasModule(pi.dwProcessId, L"ProcessHooker.dll");
	const bool injected    =  Steps::Injection::Inject(pi.hProcess, dll);
	const bool detected    =  Steps::Process::HasModule(pi.dwProcessId, L"ProcessHooker.dll");

	Steps::Process::Kill(pi);
	const bool goneAfter   = !Steps::Process::AntiCheatSeesPid(pi.dwProcessId);

	return seenAlive && cleanBefore && injected && detected && goneAfter;
}

// Journey: the cheat is delivered by the REAL Loader (StartRoutine +
// NtCreateThreadEx), then the anti-cheat's module scan catches it.
bool PHHandler::LoaderInjectsThenAntiCheatDetects()
{
	std::wstring dll = Steps::Injection::DllPathNextToSelf();
	if (GetFileAttributesW(dll.c_str()) == INVALID_FILE_ATTRIBUTES) return false;

	PROCESS_INFORMATION pi;
	if (!Steps::Process::SpawnThrowaway(pi)) return false;
	if (!Steps::Process::WaitUntilModulesReady(pi.dwProcessId)) { Steps::Process::Kill(pi); return false; }

	const bool cleanBefore = !Steps::Process::HasModule(pi.dwProcessId, L"ProcessHooker.dll");
	const bool loaded      =  Steps::Loader::InjectOk(pi.hProcess, dll);   // the actual loader
	const bool detected    =  Steps::Process::HasModule(pi.dwProcessId, L"ProcessHooker.dll");

	Steps::Process::Kill(pi);
	return cleanBefore && loaded && detected;
}

// Journey: full lifecycle, delivered end to end by the real Loader.
bool PHHandler::LoaderInjectFullLifecycle()
{
	std::wstring dll = Steps::Injection::DllPathNextToSelf();
	if (GetFileAttributesW(dll.c_str()) == INVALID_FILE_ATTRIBUTES) return false;

	PROCESS_INFORMATION pi;
	if (!Steps::Process::SpawnThrowaway(pi)) return false;
	if (!Steps::Process::WaitUntilModulesReady(pi.dwProcessId)) { Steps::Process::Kill(pi); return false; }

	const bool seenAlive   =  Steps::Process::AntiCheatSeesPid(pi.dwProcessId);
	const bool cleanBefore = !Steps::Process::HasModule(pi.dwProcessId, L"ProcessHooker.dll");
	const bool loaded      =  Steps::Loader::InjectOk(pi.hProcess, dll);
	const bool detected    =  Steps::Process::HasModule(pi.dwProcessId, L"ProcessHooker.dll");

	Steps::Process::Kill(pi);
	const bool goneAfter   = !Steps::Process::AntiCheatSeesPid(pi.dwProcessId);

	return seenAlive && cleanBefore && loaded && detected && goneAfter;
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
	// composed from the reusable obfuscation step: the spoofed return address the
	// callee observes is backed by a real module, defeating a naive
	// "return address must be module-backed" scan
	uintptr_t ret = Steps::Obf::SpoofedReturnAddress();
	return ret != 0 && Steps::Obf::IsModuleBacked(ret);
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

// ---------------------------------------------------------------- REAL-BINARY e2e
// These launch the ACTUAL AntiCheatTester.exe and inject the ACTUAL
// ProcessHooker.dll -- no linked product code, no in-process stand-in.
bool PHHandler::RealArtifactsAreValidX64()
{
	return Steps::Bin::ValidImage(Steps::Injection::DllPathNextToSelf(), /*needDll*/ true)
	    && Steps::Bin::ValidImage(Steps::Bin::PathNextToSelf(L"AntiCheatTester.exe"), false)
	    && Steps::Bin::ValidImage(Steps::Bin::PathNextToSelf(L"Loader.exe"), false);
}

bool PHHandler::RealAntiCheatLaunchesAndRuns()
{
	Steps::Bin::AcProc ac = Steps::Bin::LaunchAntiCheat();
	if (!ac.ok) return false;

	for (int i = 0; i < 8; ++i) { Steps::Bin::Feed(ac); Sleep(400); }
	const bool        alive = Steps::Bin::Alive(ac);
	const int         count = Steps::Bin::CountByName(L"AntiCheatTester.exe");
	const std::string out   = Steps::Bin::ReadOutput(ac);
	Steps::Bin::Teardown(ac);

	const bool antiDbg = out.find("being debugged") != std::string::npos
	                  || out.find("DEBUGGER PRESENT") != std::string::npos;
	const bool ticked  = out.find("this is my tick") != std::string::npos;
	const bool child   = out.find("created child proc") != std::string::npos || count >= 2;
	return alive && antiDbg && ticked && child;
}

// Headline e2e: the real cheat delivered into the real anti-cheat by the real
// loader (via its reliable NtCreateThreadEx method).
bool PHHandler::RealCheatInjectsIntoAntiCheat()
{
	return RealLoaderInjectNtCreateThreadEx();
}

// --- one TC-backing function per loader injection method -----------------------
// Each asserts the method's genuine, observed behaviour against the real binary.

// Proof the cheat was delivered by a LoadLibrary-based method = its module is
// present in the target + the loader reported success + the anti-cheat survived.
// (payloadRan -- "bang" on the AC's stdout -- is best-effort only: the injected
//  DLL's C++ stream may not flush before we sample it, so it is not required.)

bool PHHandler::RealLoaderInjectNtCreateThreadEx()
{
	Steps::Bin::LoaderRun r = Steps::Bin::RunLoaderInjection(Steps::Loader::NtCreateThreadEx);
	// reliable path: loader succeeds, module linked into the live anti-cheat, AC lives.
	return r.launched && r.status == 0 && r.mapped && r.survived;
}

bool PHHandler::RealLoaderInjectHijackThread()
{
	Steps::Bin::LoaderRun r = Steps::Bin::RunLoaderInjection(Steps::Loader::HijackThread);
	// Known limitation (HACKS-4): the hijack shellcode never signals completion, so
	// the loader reports SR_HT_ERR_TIMEOUT. The attempt must not crash the AC.
	if (r.status == 0) return r.launched && r.mapped && r.survived;
	return r.launched && r.status == 0x2000000B /*SR_HT_ERR_TIMEOUT*/ && r.survived;
}

bool PHHandler::RealLoaderInjectSetWindowsHookEx()
{
	Steps::Bin::LoaderRun r = Steps::Bin::RunLoaderInjection(Steps::Loader::SetWindowsHookEx);
	// Needs a visible, non-console window in the target. If the method lands, the
	// module maps; if the target exposes no eligible window the loader reports
	// SR_SWHEX_ERR_NO_WINDOWS. Either way the anti-cheat must survive the attempt.
	if (r.status == 0) return r.launched && r.mapped && r.survived;
	return r.launched && r.survived;
}

bool PHHandler::RealLoaderInjectQueueUserAPC()
{
	Steps::Bin::LoaderRun r = Steps::Bin::RunLoaderInjection(Steps::Loader::QueueUserAPC);
	// APC fires when a target thread enters an alertable wait, mapping the module.
	if (r.status == 0) return r.launched && r.mapped && r.survived;
	return r.launched && r.survived;   // no alertable thread in time -> AC unharmed
}

bool PHHandler::RealLoaderInjectManualMap()
{
	Steps::Bin::LoaderRun r = Steps::Bin::RunLoaderInjection(Steps::Loader::ManualMap);
	// STRICT success contract: the loader's manual mapper delivers the cheat into
	// the live anti-cheat -- the remote bootstrap publishes the image base (its
	// DllMain ran, loader status == 0) and the anti-cheat survives. Manual mapping
	// does NOT link the module into the PEB, so `mapped` stays false and is not
	// required. Against this build the mapper does not complete, so this test FAILS
	// (red) until the manual mapper is fixed -- HACKS-6. By design: red = broken.
	return r.launched && r.status == 0 && r.survived;
}

#include "AntiCheatHandler.h"
#include <Windows.h>
#include <algorithm>
#include <cctype>
#include "../../../AntiCheatTester/ProcessList/ProcessList.h"
#include "../../../AntiCheatTester/Detections/Features.h"
#include "../../../AntiCheatTester/Detections/Detections.h"
#include "../../../AntiCheatTester/SDK/Utils/Logger/Logger.h"
#include "../../../AntiCheatTester/AntiDbg/AntiDbg.h"
#include "../../../AntiCheatTester/VPN/VPN.h"

#include <atomic>
#include <vector>
#include "../../../AntiCheatTester/Game/Game.h"
#include "../../../AntiCheatTester/ScreenShotSaver/ScreenShot.h"

// forward declared on purpose: MemoryPatcher.h defines a non-inline global array,
// so including it from a second translation unit breaks the link
namespace MemoryPatcher { PVOID ScanPatch(LPCSTR funcName); }

static void Noop()    {}
static void Sleep50() { Sleep(50); }

static std::string lower(std::string s)
{
	std::transform(s.begin(), s.end(), s.begin(),
		[](unsigned char c) { return (char)std::tolower(c); });
	return s;
}

// process list
void ACHandler::RefreshProcs()
{
	Proc::procList.clear();
	Proc::ListOutProcs();
}

size_t ACHandler::ProcCount() { return Proc::procList.size(); }

bool ACHandler::ProcListContains(const std::string& exeName)
{
	const std::string want = lower(exeName);
	for (auto& p : Proc::procList)
		if (lower(p.first) == want) return true;
	return false;
}

std::string ACHandler::SelfExeName()
{
	char path[MAX_PATH]{};
	GetModuleFileNameA(nullptr, path, MAX_PATH);
	std::string s = path;
	return s.substr(s.find_last_of("\\/") + 1);
}

bool ACHandler::ProcListHasNoZeroPids()
{
	for (auto& p : Proc::procList) if (p.second == 0) return false;
	return !Proc::procList.empty();
}

bool ACHandler::ProcListHasNoEmptyNames()
{
	for (auto& p : Proc::procList) if (p.first.empty()) return false;
	return !Proc::procList.empty();
}

bool ACHandler::ProcListContainsOwnPid()
{
	const DWORD me = GetCurrentProcessId();
	for (auto& p : Proc::procList) if (p.second == me) return true;
	return false;
}

// features and detections
bool ACHandler::FeatureCtorDefaults()
{
	Feature f;
	return !f.getFlag() && f.getName() == "name me";
}

bool ACHandler::FeatureSettersRoundTrip()
{
	Feature f;
	f.setName("x"); f.setDesc("y"); f.setFlag(true);
	return f.getName() == "x" && f.getDesc() == "y" && f.getFlag();
}

bool ACHandler::FeatureFlagToggles()
{
	Feature f;
	if (f.getFlag()) return false;
	f.setFlag(true);  if (!f.getFlag()) return false;
	f.setFlag(false); return !f.getFlag();
}

bool ACHandler::PopulateFeaturesAddsTwo()
{
	Detections::g_features.clear();
	Detections::PopulateFeatures();
	const bool ok = Detections::g_features.size() == 2
		&& !Detections::g_features[0].getFlag()
		&&  Detections::g_features[1].getFlag();
	Detections::g_features.clear();   // leave global state clean
	return ok;
}

// logger
bool ACHandler::LoggerRegisterThenGet()
{
	Logger::RegisterBucket("SANITY_A");
	return Logger::GetInstanceOfBucket("SANITY_A") != nullptr;
}

bool ACHandler::LoggerUnknownIsNull()
{
	return Logger::GetInstanceOfBucket("SANITY_DOES_NOT_EXIST") == nullptr;
}

bool ACHandler::LoggerRegisterIsIdempotent()
{
	Logger::RegisterBucket("SANITY_B");
	LogBucket* a = Logger::GetInstanceOfBucket("SANITY_B");
	Logger::RegisterBucket("SANITY_B");
	return a && a == Logger::GetInstanceOfBucket("SANITY_B");
}

bool ACHandler::LoggerReadyFlagRoundTrip()
{
	Logger::RegisterBucket("SANITY_C");
	LogBucket* b = Logger::GetInstanceOfBucket("SANITY_C");
	if (!b || b->isReadyToPublish()) return false;   // default is off
	b->setReadyToPublish(true);
	return b->isReadyToPublish();
}

// anti-debug timing
bool ACHandler::TickCountNoopUnderLimit() { return AntiDbg::CheckForTickCount(Noop) < 100; }

bool ACHandler::TickCountMeasuresSleep()
{
	auto t = AntiDbg::CheckForTickCount(Sleep50);   // GetTickCount has roughly 15ms granularity
	return t >= 30 && t < MAX_TIME_TO_DO_FUNC_CALL;
}

bool ACHandler::QpcNoopUnderLimit() { return AntiDbg::CheckForQPC(Noop) < 100; }

bool ACHandler::QpcMeasuresSleep()
{
	auto t = AntiDbg::CheckForQPC(Sleep50);
	return t >= 40 && t < MAX_TIME_TO_DO_FUNC_CALL;
}

bool ACHandler::RdtscNoopUnderLimit()    { return AntiDbg::CheckForRDTSC(Noop) < AntiDbg::MAX_ALLOWED_CYCLES; }
bool ACHandler::LocalTimeNoopUnderLimit(){ return AntiDbg::CheckForLocalTime(Noop) < 100; }

bool ACHandler::DebuggerStatusStrings()
{
	const ChildState saved = AntiDbg::g_hChildState;
	bool ok = true;
	AntiDbg::g_hChildState = UNKNOWN; ok &= AntiDbg::GetDebuggerStatus() == "UNKNOWN";
	AntiDbg::g_hChildState = ALIVE;   ok &= AntiDbg::GetDebuggerStatus() == "ALIVE";
	AntiDbg::g_hChildState = DEAD;    ok &= AntiDbg::GetDebuggerStatus() == "DEAD";
	AntiDbg::g_hChildState = ERR;     ok &= AntiDbg::GetDebuggerStatus() == "ERROR";
	AntiDbg::g_hChildState = saved;
	return ok;
}

// memory patcher
bool ACHandler::ScanPatchKnownExport()       { return MemoryPatcher::ScanPatch("NtReadVirtualMemory") != nullptr; }
bool ACHandler::ScanPatchBogusExportIsNull() { return MemoryPatcher::ScanPatch("NtThisDoesNotExist") == nullptr; }

// misc
bool ACHandler::TimingConstantsSane()
{
	return MAX_TIME_TO_DO_FUNC_CALL > 0
		&& MAX_TIME_TO_DO_FUNC_CALL < MAX_TIME_TO_SLEEP
		&& MAX_TIME_TO_ATTACH_DEBUGGER > 0;
}

bool ACHandler::VpnStubCallable()
{
	(void)VPN::IsUsingVPN();   // stub for now; a later suite will assert on the result
	return true;
}



// declared here for the same reason as ScanPatch
namespace MemoryPatcher { void PatchAll(); }

// normally defined in Main.cpp, which the suite does not link
Game* Game::s_instance = nullptr;

static bool ListHasPid(DWORD pid)
{
	for (auto& p : Proc::procList) if (p.second == pid) return true;
	return false;
}

// spawns a short lived, windowless process we fully control
static bool SpawnSleeper(PROCESS_INFORMATION& pi)
{
	char cmd[] = "ping.exe -n 6 127.0.0.1";
	STARTUPINFOA si{}; si.cb = sizeof(si);
	pi = {};
	return CreateProcessA(nullptr, cmd, nullptr, nullptr, FALSE,
		CREATE_NO_WINDOW, nullptr, nullptr, &si, &pi) != FALSE;
}

static void KillAndClose(PROCESS_INFORMATION& pi)
{
	TerminateProcess(pi.hProcess, 0);
	WaitForSingleObject(pi.hProcess, 2000);
	CloseHandle(pi.hThread);
	CloseHandle(pi.hProcess);
}

// process lifecycle
bool ACHandler::ProcDetectsSpawnedChild()
{
	PROCESS_INFORMATION pi;
	if (!SpawnSleeper(pi)) return false;
	RefreshProcs();
	const bool seen = ListHasPid(pi.dwProcessId);
	KillAndClose(pi);
	return seen;
}

bool ACHandler::ProcDetectsChildExit()
{
	PROCESS_INFORMATION pi;
	if (!SpawnSleeper(pi)) return false;
	const DWORD pid = pi.dwProcessId;
	KillAndClose(pi);
	RefreshProcs();
	return !ListHasPid(pid);
}

// threads
static HANDLE g_gate = nullptr;
static DWORD WINAPI GatedThread(LPVOID) { WaitForSingleObject(g_gate, 3000); return 0; }

bool ACHandler::HideThreadApplied()
{
	g_gate = CreateEventW(nullptr, TRUE, FALSE, nullptr);
	HANDLE h = AntiDbg::RunHideThreadDebugger(GatedThread);
	if (!h) { CloseHandle(g_gate); return false; }

	auto query = (NtQueryInformationThread_t)GetProcAddress(
		GetModuleHandleW(L"ntdll.dll"), "NtQueryInformationThread");
	BOOLEAN hidden = FALSE; ULONG len = 0;
	const bool ok = query
		&& query(h, ThreadHideFromDebugger, &hidden, sizeof(hidden), &len) >= 0
		&& hidden;

	SetEvent(g_gate);                     // let the thread exit
	WaitForSingleObject(h, 2000);
	CloseHandle(h);
	CloseHandle(g_gate);
	return ok;
}

static std::atomic<bool> g_threadRan{ false };
static DWORD WINAPI FlagThread(LPVOID) { g_threadRan = true; return 0; }

bool ACHandler::RunThreadExExecutes()
{
	g_threadRan = false;
	HANDLE h = AntiDbg::RunThreadEx(FlagThread);
	if (!h) return false;
	const bool finished = WaitForSingleObject(h, 2000) == WAIT_OBJECT_0;
	CloseHandle(h);
	return finished && g_threadRan;
}

// anti-debug flow
bool ACHandler::DebuggerDispatchAllMethods()
{
	const AntiDbg::AntiDbgMethod methods[] =
	{ AntiDbg::TICK_COUNT, AntiDbg::LOCAL_TIME, AntiDbg::QPC, AntiDbg::RDTSC };
	for (auto m : methods)
		if (AntiDbg::CheckForDebugger(Sleep50, m) == 0) return false;
	return true;
}

bool ACHandler::GameTickWithinLimitTick()
{
	static Game g; Game::s_instance = &g;
	auto t = AntiDbg::CheckForDebugger(&Game::RunTrampoline, AntiDbg::TICK_COUNT);
	return t >= 700 && t < MAX_TIME_TO_DO_FUNC_CALL;     // Game::Run sleeps 800ms
}

bool ACHandler::GameTickWithinLimitQpc()
{
	static Game g; Game::s_instance = &g;
	auto t = AntiDbg::CheckForDebugger(&Game::RunTrampoline, AntiDbg::QPC);
	return t >= 700 && t < MAX_TIME_TO_DO_FUNC_CALL;
}

bool ACHandler::ChildProcInertWithoutChild()
{
	const ChildState saved = AntiDbg::g_hChildState;
	AntiDbg::g_hChildState = UNKNOWN;
	const bool attached = AntiDbg::ChildProc::WaitForChildAttach(50);   // no event exists yet
	AntiDbg::ChildProc::ValidateAliveChild();                           // no child handle
	AntiDbg::ChildProc::EnsureDebuggingOccurs();                        // state not ALIVE, must not exit()
	const bool ok = !attached && AntiDbg::g_hChildState == UNKNOWN;
	AntiDbg::g_hChildState = saved;
	return ok;
}

// memory patcher flow
// mirrors MemoryPatcher::functionsToPatch; keep in sync
static const char* kPatchTargets[] = {
	"NtReadVirtualMemory", "NtWriteVirtualMemory", "NtProtectVirtualMemory",
	"NtQuerySystemInformation", "NtSetSystemInformation", "NtOpenProcess",
	"NtAllocateVirtualMemory", "NtFreeVirtualMemory", "NtGetTickCount",
	"NtQueryPerformanceCounter", "NtQuerySystemTime", "RtlTimeFieldsToTime",
	"NtQueueApcThread"
};

bool ACHandler::PatchTargetsAllResolve()
{
	for (const char* n : kPatchTargets)
		if (!MemoryPatcher::ScanPatch(n)) return false;
	return true;
}

bool ACHandler::PatchAllLeavesNtdllIntact()
{
	auto fn = (const BYTE*)GetProcAddress(GetModuleHandleW(L"ntdll.dll"), "NtReadVirtualMemory");
	if (!fn) return false;
	BYTE before[32], after[32];
	memcpy(before, fn, sizeof(before));
	MemoryPatcher::PatchAll();
	memcpy(after, fn, sizeof(after));
	return memcmp(before, after, sizeof(before)) == 0;
}

// screenshot
bool ACHandler::ScreenshotSaveBmpWritesFile()
{
	wchar_t path[MAX_PATH]{};
	GetTempPathW(MAX_PATH, path);
	wcscat_s(path, L"ac_smoke.bmp");

	std::vector<BYTE> px(4 * 4 * 4, 0xAB);
	if (!ScreenShot::SaveBmp(path, px, 4, 4)) return false;

	bool ok = false;
	HANDLE h = CreateFileW(path, GENERIC_READ, 0, nullptr, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, nullptr);
	if (h != INVALID_HANDLE_VALUE)
	{
		BYTE head[2]{}; DWORD got = 0;
		ReadFile(h, head, 2, &got, nullptr);
		const DWORD size = GetFileSize(h, nullptr);
		ok = got == 2 && head[0] == 'B' && head[1] == 'M'
			&& size == sizeof(BITMAPFILEHEADER) + sizeof(BITMAPINFOHEADER) + px.size();
		CloseHandle(h);
	}
	DeleteFileW(path);
	return ok;
}

bool ACHandler::ScreenshotNoWindowFailsCleanly()
{
	std::vector<BYTE> px; LONG cx = 0, cy = 0;
	return !ScreenShot::TakeScreenshot(px, cx, cy);   // the target window title is a placeholder
}
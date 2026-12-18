#include "AntiCheatHandler.h"
#include "../Steps/Steps.h"
#include <Windows.h>
#include <algorithm>
#include <cctype>
#include "../../../Argus-AntiCheat/ProcessList/ProcessList.h"
#include "../../../Argus-AntiCheat/Detections/Features.h"
#include "../../../Argus-AntiCheat/Detections/Detections.h"
#include "../../../Argus-AntiCheat/SDK/Utils/Logger/Logger.h"
#include "../../../Argus-AntiCheat/AntiDbg/AntiDbg.h"
#include "../../../Argus-AntiCheat/VPN/VPN.h"

#include <atomic>
#include <vector>
#include "../../../Argus-AntiCheat/Game/Game.h"
#include "../../../Argus-AntiCheat/ScreenShotSaver/ScreenShot.h"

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

// features and detections (via FeatureSteps)
bool ACHandler::FeatureCtorDefaults()    { return Steps::Feature::DefaultIsUnflagged(); }
bool ACHandler::FeatureSettersRoundTrip(){ return Steps::Feature::SettersRoundTrip(); }
bool ACHandler::FeatureFlagToggles()     { return Steps::Feature::FlagToggles(); }
bool ACHandler::PopulateFeaturesAddsTwo(){ return Steps::Feature::PopulateAddsTwo(); }

// logger (via LoggerSteps)
bool ACHandler::LoggerRegisterThenGet()     { return Steps::Log::RegisterThenGet("SANITY_A"); }
bool ACHandler::LoggerUnknownIsNull()       { return Steps::Log::UnknownIsNull("SANITY_DOES_NOT_EXIST"); }
bool ACHandler::LoggerRegisterIsIdempotent(){ return Steps::Log::RegisterIsIdempotent("SANITY_B"); }
bool ACHandler::LoggerReadyFlagRoundTrip()  { return Steps::Log::ReadyFlagRoundTrip("SANITY_C"); }

// anti-debug timing (via TimingSteps)
bool ACHandler::TickCountNoopUnderLimit() { return Steps::Timing::MeasureNoop(Steps::Timing::TickCount) < 100; }

bool ACHandler::TickCountMeasuresSleep()
{
	auto t = Steps::Timing::MeasureSleep(Steps::Timing::TickCount, 50);   // ~15ms granularity
	return t >= 30 && t < MAX_TIME_TO_DO_FUNC_CALL;
}

bool ACHandler::QpcNoopUnderLimit() { return Steps::Timing::MeasureNoop(Steps::Timing::QPC) < 100; }

bool ACHandler::QpcMeasuresSleep()
{
	auto t = Steps::Timing::MeasureSleep(Steps::Timing::QPC, 50);
	return t >= 40 && t < MAX_TIME_TO_DO_FUNC_CALL;
}

bool ACHandler::RdtscNoopUnderLimit()    { return Steps::Timing::MeasureNoop(Steps::Timing::RDTSC) < Steps::Timing::MaxAllowedCycles(); }
bool ACHandler::LocalTimeNoopUnderLimit(){ return Steps::Timing::MeasureNoop(Steps::Timing::LocalTime) < 100; }

bool ACHandler::DebuggerStatusStrings()
{
	return Steps::Timing::DebuggerStatusFor(UNKNOWN) == "UNKNOWN"
		&& Steps::Timing::DebuggerStatusFor(ALIVE)   == "ALIVE"
		&& Steps::Timing::DebuggerStatusFor(DEAD)    == "DEAD"
		&& Steps::Timing::DebuggerStatusFor(ERR)     == "ERROR";
}

// memory patcher (via PatcherSteps)
bool ACHandler::ScanPatchKnownExport()       { return Steps::Patcher::Scan("NtReadVirtualMemory") != nullptr; }
bool ACHandler::ScanPatchBogusExportIsNull() { return Steps::Patcher::Scan("NtThisDoesNotExist") == nullptr; }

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



// normally defined in Main.cpp, which the suite does not link
Game* Game::s_instance = nullptr;

// process lifecycle (composed from the reusable process steps)
bool ACHandler::ProcDetectsSpawnedChild()
{
	PROCESS_INFORMATION pi;
	if (!Steps::Process::SpawnThrowaway(pi)) return false;
	const bool seen = Steps::Process::AntiCheatSeesPid(pi.dwProcessId);
	Steps::Process::Kill(pi);
	return seen;
}

bool ACHandler::ProcDetectsChildExit()
{
	PROCESS_INFORMATION pi;
	if (!Steps::Process::SpawnThrowaway(pi)) return false;
	const DWORD pid = pi.dwProcessId;
	Steps::Process::Kill(pi);
	return !Steps::Process::AntiCheatSeesPid(pid);
}

// detection scenarios (cheat tampers / spawns; anti-cheat detects, heals, enumerates)
bool ACHandler::InlineHookDetectedAndRestored()
{
	BYTE orig[8];
	BYTE* f = Steps::Hook::TamperExport("NtQueueApcThread", orig);
	if (!f) return false;

	const bool tampered = Steps::Hook::Changed(f, orig);
	Steps::Patcher::Scan("NtQueueApcThread");              // anti-cheat detects + restores
	const bool restored = !Steps::Hook::Changed(f, orig);

	if (!restored) Steps::Hook::ForceRestore(f, orig);
	return tampered && restored;
}

bool ACHandler::CleanFunctionNotFlagged()
{
	BYTE* f = Steps::Hook::NtdllExport("NtSetSystemInformation");
	if (!f) return false;
	BYTE before[8]; memcpy(before, f, 8);
	Steps::Patcher::Scan("NtSetSystemInformation");        // untampered -> no change
	return !Steps::Hook::Changed(f, before);
}

bool ACHandler::PatchAllRestoresTamper()
{
	BYTE orig[8];
	BYTE* f = Steps::Hook::TamperExport("NtSetSystemInformation", orig);
	if (!f) return false;

	const bool tampered = Steps::Hook::Changed(f, orig);
	Steps::Patcher::SweepAll();                            // full sweep heals it
	const bool restored = !Steps::Hook::Changed(f, orig);

	if (!restored) Steps::Hook::ForceRestore(f, orig);
	return tampered && restored;
}

// e2e: a REAL redirecting inline hook on a watched ntdll export, healed end-to-end
// by the anti-cheat's full PatchAll sweep -- the same entrypoint the product uses to
// "force back" original ntdll bytes. Unlike the tamper TCs (an 8-byte scribble), this
// installs an actual `mov rax,detour; jmp rax` absolute hook and asserts the WHOLE
// 32-byte prologue window is byte-for-byte original again after the sweep. The hooked
// stub is never executed; a miss is force-restored so ntdll is never left hooked.
bool ACHandler::InlineHookRepatchedByAntiCheatSweep()
{
	BYTE original[32];
	BYTE* f = Steps::Hook::CapturePrologue("NtQueueApcThread", original);
	if (!f) return false;

	if (!Steps::Hook::InstallInlineHook(f, Steps::Hook::DummyDetour()))
	{
		Steps::Hook::RestorePrologue(f, original);        // defensive: leave nothing behind
		return false;
	}

	const bool hooked = Steps::Hook::PrologueChanged(f, original);  // the redirect landed

	Steps::Patcher::SweepAll();                            // anti-cheat sweeps + repatches

	const bool repatched = !Steps::Hook::PrologueChanged(f, original);  // original bytes back

	if (!repatched) Steps::Hook::RestorePrologue(f, original);  // never leave ntdll hooked
	return hooked && repatched;
}

bool ACHandler::ProcessAppearsThenExits()
{
	PROCESS_INFORMATION pi;
	if (!Steps::Process::SpawnThrowaway(pi)) return false;
	const bool seenAlive = Steps::Process::AntiCheatSeesPid(pi.dwProcessId);
	Steps::Process::Kill(pi);
	const bool goneAfter = !Steps::Process::AntiCheatSeesPid(pi.dwProcessId);
	return seenAlive && goneAfter;
}

// threads (via ThreadSteps)
bool ACHandler::HideThreadApplied()   { return Steps::Thread::HiddenThreadFlagSet(); }
bool ACHandler::RunThreadExExecutes() { return Steps::Thread::RunThreadCompletes(); }

// anti-debug flow (via TimingSteps)
bool ACHandler::DebuggerDispatchAllMethods()
{
	const Steps::Timing::Method methods[] =
	{ Steps::Timing::TickCount, Steps::Timing::LocalTime, Steps::Timing::QPC, Steps::Timing::RDTSC };
	for (auto m : methods)
		if (Steps::Timing::MeasureSleep(m, 50) == 0) return false;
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
		if (!Steps::Patcher::Scan(n)) return false;
	return true;
}

bool ACHandler::PatchAllLeavesNtdllIntact()
{
	auto fn = (const BYTE*)GetProcAddress(GetModuleHandleW(L"ntdll.dll"), "NtReadVirtualMemory");
	if (!fn) return false;
	BYTE before[32], after[32];
	memcpy(before, fn, sizeof(before));
	Steps::Patcher::SweepAll();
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
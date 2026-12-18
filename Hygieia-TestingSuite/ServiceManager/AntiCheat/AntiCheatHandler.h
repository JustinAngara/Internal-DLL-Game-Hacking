#pragma once
#include <string>
#include "../ServiceManager.h"

// Thin abstraction over AntiCheatTester so tests never touch its internals directly.
// Each helper returns a plain bool or value, so a test case is usually one line.
namespace ACHandler
{
	// process list
	void   RefreshProcs();
	size_t ProcCount();
	bool   ProcListContains(const std::string& exeName);
	std::string SelfExeName();
	bool   ProcListHasNoZeroPids();
	bool   ProcListHasNoEmptyNames();
	bool   ProcListContainsOwnPid();

	// features and detections
	bool FeatureCtorDefaults();
	bool FeatureSettersRoundTrip();
	bool FeatureFlagToggles();
	bool PopulateFeaturesAddsTwo();

	// logger
	bool LoggerRegisterThenGet();
	bool LoggerUnknownIsNull();
	bool LoggerRegisterIsIdempotent();
	bool LoggerReadyFlagRoundTrip();

	// anti-debug timing
	bool TickCountNoopUnderLimit();
	bool TickCountMeasuresSleep();
	bool QpcNoopUnderLimit();
	bool QpcMeasuresSleep();
	bool RdtscNoopUnderLimit();
	bool LocalTimeNoopUnderLimit();
	bool DebuggerStatusStrings();

	// memory patcher
	bool ScanPatchKnownExport();
	bool ScanPatchBogusExportIsNull();

	// misc
	bool TimingConstantsSane();
	bool VpnStubCallable();

	// process lifecycle
	bool ProcDetectsSpawnedChild();
	bool ProcDetectsChildExit();

	// threads
	bool HideThreadApplied();
	bool RunThreadExExecutes();

	// anti-debug flow
	bool DebuggerDispatchAllMethods();
	bool GameTickWithinLimitTick();
	bool GameTickWithinLimitQpc();
	bool ChildProcInertWithoutChild();

	// memory patcher flow
	bool PatchTargetsAllResolve();
	bool PatchAllLeavesNtdllIntact();

	// screenshot
	bool ScreenshotSaveBmpWritesFile();
	bool ScreenshotNoWindowFailsCleanly();

	// server (implemented in AntiCheatNetwork.cpp)
	bool ServerAcceptsValidJson();
	bool ServerRejectsMalformedJson();

	// detection scenarios (cheat tampers, anti-cheat detects/heals) -- owned by
	// the anti-cheat because the behaviour under test is its detection/restore
	bool InlineHookDetectedAndRestored();
	bool CleanFunctionNotFlagged();
	bool PatchAllRestoresTamper();
	bool InlineHookRepatchedByAntiCheatSweep();  // e2e: real jmp hook -> PatchAll -> original bytes
	bool ProcessAppearsThenExits();
}
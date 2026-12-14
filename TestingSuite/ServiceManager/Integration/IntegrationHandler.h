#pragma once
#include "../ServiceManager.h"

// Cross-service tests: ProcessHooker cheat techniques pitted against the
// AntiCheat detectors. This is where the two abstractions meet, so it gets its
// own handler rather than living under either service alone.
namespace IntegHandler
{
	// ProcessHooker tamper  vs  AntiCheat MemoryPatcher (detect + restore)
	bool InlineHookDetectedAndRestored();   // ScanPatch restores a tampered export
	bool CleanFunctionLeftIntact();         // untampered export is not touched
	bool PatchAllRestoresTamper();          // PatchAll restores a tampered export

	// ProcessHooker SpoofRet  vs  a naive "return must be module-backed" heuristic
	bool SpoofedReturnDefeatsModuleScan();  // the spoof evades the heuristic
}

#pragma once
#include "../Shared/Data.h"
#include "../ServiceManager/Services.h"
// [3000, 3999] is reserved for INTEGRATION (cheat technique vs anti-cheat)

// ProcessHooker tamper vs AntiCheat MemoryPatcher
inline bool tc3000_fn() { return IntegHandler::InlineHookDetectedAndRestored(); }
inline bool tc3001_fn() { return IntegHandler::CleanFunctionLeftIntact(); }
inline bool tc3002_fn() { return IntegHandler::PatchAllRestoresTamper(); }

inline TestCase tc3000{ tc3000_fn, "INTEG hook restored",  "ScanPatch restores tamper",
	"1) Save an ntdll export's prologue. 2) Overwrite it with an inline-hook pattern (E9 jmp + padding). 3) Call MemoryPatcher::ScanPatch. 4) Compare against the saved bytes (force-restore if the detector misses).",
	"The anti-cheat detects the tamper and restores the original prologue." };
inline TestCase tc3001{ tc3001_fn, "INTEG clean intact",   "untampered left alone",
	"1) Snapshot an untampered ntdll export. 2) Call ScanPatch on it. 3) Compare bytes.",
	"ScanPatch leaves a clean function unchanged (no false positive)." };
inline TestCase tc3002{ tc3002_fn, "INTEG PatchAll heals", "PatchAll restores tamper",
	"1) Tamper an ntdll export's prologue. 2) Call MemoryPatcher::PatchAll() (full sweep). 3) Compare against the saved bytes.",
	"PatchAll restores the tampered export." };

// ProcessHooker SpoofRet vs a naive module-origin heuristic (cheat evades)
inline bool tc3003_fn() { return IntegHandler::SpoofedReturnDefeatsModuleScan(); }
inline TestCase tc3003{ tc3003_fn, "INTEG spoof evades",   "spoofed ret passes check",
	"1) Invoke a callee via ProcessHooker's SpoofRet. 2) Check the observed return address with the module-origin heuristic (IsInValidMemoryRegion).",
	"The spoof wins: the return address passes a naive \"must be module-backed\" check." };

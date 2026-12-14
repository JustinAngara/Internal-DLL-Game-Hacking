#pragma once
#include "../Shared/Data.h"
#include "../ServiceManager/Services.h"
// [2000, 2999] is reserved for REGRESSION
// 2000-2099 anti cheat, 2100-2199 cheat engine, 2200-2299 loader
//
// Regression pins behaviour that has broken before or must not drift. These
// start as a thin set over the service handlers; add a tc#### here as each
// fixed bug earns a guard.

// ANTI CHEAT: ntdll stays intact after a patch pass (guards the scan/restore path)
inline bool tc2000_fn() { return ACHandler::PatchAllLeavesNtdllIntact(); }
inline bool tc2001_fn() { return ACHandler::TimingConstantsSane(); }
inline bool tc2002_fn() { return ACHandler::InlineHookDetectedAndRestored(); }

inline TestCase tc2000{ tc2000_fn, "AC ntdll intact",  "PatchAll leaves bytes",
	"1) Snapshot NtReadVirtualMemory's bytes. 2) Run PatchAll(). 3) Compare the bytes.",
	"A clean function is left byte-identical (guards against false restores)." };
inline TestCase tc2001{ tc2001_fn, "AC timing consts", "limits ordered sanely",
	"1) Read the anti-debug timing constants.",
	"MAX_TIME_TO_DO_FUNC_CALL in (0, MAX_TIME_TO_SLEEP) and MAX_TIME_TO_ATTACH_DEBUGGER > 0." };
inline TestCase tc2002{ tc2002_fn, "AC hook restored", "guards MemoryPatcher unhook",
	"1) Tamper an ntdll export's prologue with an inline-hook pattern. 2) Call MemoryPatcher::ScanPatch. 3) Compare against the saved bytes.",
	"The anti-cheat still detects and restores a hook (guards the clean-copy-from-disk fix)." };

// PROCESS HOOKER: contracts other modules depend on + the shipped artifact
inline bool tc2100_fn() { return PHHandler::MemoryNopConstantIs0x90(); }
inline bool tc2101_fn() { return PHHandler::PatternToBytesWildcardMixed(); }
inline bool tc2102_fn() { return PHHandler::HelperUnicodeRoundTrip(); }
inline bool tc2103_fn() { return PHHandler::GetModuleBaseMatchesWinApi(); }
inline bool tc2104_fn() { return PHHandler::DllImageIsValidX64Dll(); }

inline TestCase tc2100{ tc2100_fn, "PH NOP constant",   "Memory::NOP == 0x90",
	"1) Read the Memory::NOP constant that other modules depend on.",
	"Still equals 0x90." };
inline TestCase tc2101{ tc2101_fn, "PH pattern wildcard","? and ?? -> -1",
	"1) Parse \"48 ? 8B ?? 90\" via PatternToBytes.",
	"Wildcards map to -1: {0x48, -1, 0x8B, -1, 0x90}." };
inline TestCase tc2102{ tc2102_fn, "PH str unicode",    "cafe accent round trip",
	"1) Round-trip a UTF-8 accented string through str2wstr/wstr2str.",
	"Round-trips back exactly (no data loss)." };
inline TestCase tc2103{ tc2103_fn, "PH GetModuleBase",  "matches GetModuleHandle",
	"1) GetModuleBase(\"kernel32.dll\") vs GetModuleHandleA.",
	"Non-zero and equal." };
inline TestCase tc2104{ tc2104_fn, "PH DLL image valid","shipped x64 DLL loadable",
	"1) Load ProcessHooker.dll as an image (no DllMain) and read its NT headers.",
	"The shipped artifact stays a valid, loadable x64 DLL." };

// LOADER: resolver must agree with the real loader
inline bool tc2200_fn() { return LDHandler::ResolvedAddressMatchesWinApi(); }
inline TestCase tc2200{ tc2200_fn, "LD matches WinAPI", "same addr as ::GetProcAddr",
	"1) Resolve kernel32!GetProcAddress via the Loader's export walk. 2) Compare to ::GetProcAddress.",
	"The resolver keeps agreeing with the real loader." };

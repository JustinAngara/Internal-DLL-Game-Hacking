#pragma once
#include "../Shared/Data.h"
#include "../ServiceManager/Services.h"
// [0,999] is reserved for SANITY
// 0-99 anti cheat, 100-199 cheat engine, 200-299 loader

// ANTI CHEAT: process list
inline bool tc0_fn()  { ACHandler::RefreshProcs(); return ACHandler::ProcCount() > 0; }
inline bool tc1_fn()  { ACHandler::RefreshProcs(); return ACHandler::ProcListContains(ACHandler::SelfExeName()); }
inline bool tc2_fn()  { ACHandler::RefreshProcs(); return ACHandler::ProcListContainsOwnPid(); }
inline bool tc3_fn()  { ACHandler::RefreshProcs(); return ACHandler::ProcListHasNoZeroPids(); }
inline bool tc4_fn()  { ACHandler::RefreshProcs(); return ACHandler::ProcListHasNoEmptyNames(); }

inline TestCase tc0{ tc0_fn, "AC proc enum non-empty", "procList has entries",
	"1) Refresh the process list (clear, then enumerate via EnumProcesses). 2) Count the entries.",
	"The enumerated process list is non-empty." };
inline TestCase tc1{ tc1_fn, "AC proc sees own exe",   "own exe name in procList",
	"1) Refresh the process list. 2) Resolve this test exe's own file name. 3) Case-insensitively search the list for it.",
	"The running executable's name appears in the list." };
inline TestCase tc2{ tc2_fn, "AC proc sees own PID",   "current PID present",
	"1) Refresh the process list. 2) Compare each entry's PID against GetCurrentProcessId().",
	"An entry matches the current process PID." };
inline TestCase tc3{ tc3_fn, "AC proc no zero PIDs",   "PID 0 filtered",
	"1) Refresh the process list. 2) Inspect every entry's PID.",
	"No entry has PID 0 (the idle process is filtered out)." };
inline TestCase tc4{ tc4_fn, "AC proc no empty names", "every entry has a name",
	"1) Refresh the process list. 2) Inspect every entry's name string.",
	"Every entry has a non-empty name." };

// ANTI CHEAT: features
inline bool tc5_fn()  { return ACHandler::FeatureCtorDefaults() && ACHandler::FeatureSettersRoundTrip(); }
inline bool tc6_fn()  { return ACHandler::FeatureFlagToggles(); }
inline bool tc7_fn()  { return ACHandler::PopulateFeaturesAddsTwo(); }

inline TestCase tc5{ tc5_fn, "AC Feature defaults", "ctor + setters round-trip",
	"1) Default-construct a Feature; read its flag and name. 2) Construct another, set name/desc/flag, read them back.",
	"Default is unflagged with the default name; setters round-trip their values." };
inline TestCase tc6{ tc6_fn, "AC Feature flag",     "false, true, false",
	"1) Construct a Feature. 2) Toggle its flag false -> true -> false, reading after each change.",
	"The flag reflects each toggle." };
inline TestCase tc7{ tc7_fn, "AC PopulateFeatures", "adds 2, second flagged",
	"1) Clear the global feature list. 2) Call PopulateFeatures(). 3) Inspect count and flags. 4) Clear the list again.",
	"Exactly 2 features are added; the first is unflagged and the second is flagged." };

// ANTI CHEAT: logger
inline bool tc8_fn()  { return ACHandler::LoggerRegisterThenGet(); }
inline bool tc9_fn()  { return ACHandler::LoggerUnknownIsNull(); }
inline bool tc10_fn() { return ACHandler::LoggerRegisterIsIdempotent(); }
inline bool tc11_fn() { return ACHandler::LoggerReadyFlagRoundTrip(); }

inline TestCase tc8  { tc8_fn,  "AC Logger register/get", "bucket retrievable",
	"1) Register a named log bucket. 2) Look it up by name.",
	"The bucket is retrievable (non-null)." };
inline TestCase tc9  { tc9_fn,  "AC Logger unknown",      "unregistered gives nullptr",
	"1) Look up a bucket name that was never registered.",
	"Returns nullptr." };
inline TestCase tc10 { tc10_fn, "AC Logger idempotent",   "re-register keeps pointer",
	"1) Register a bucket and capture its pointer. 2) Register the same name again. 3) Look it up.",
	"The pointer is unchanged; re-registering is idempotent." };
inline TestCase tc11 { tc11_fn, "AC Logger ready flag",   "default off, settable",
	"1) Register a bucket. 2) Read its ready-to-publish flag. 3) Set it true and read again.",
	"Flag defaults to off and is settable to on." };

// ANTI CHEAT: anti-debug timing
inline bool tc12_fn() { return ACHandler::TickCountNoopUnderLimit(); }
inline bool tc13_fn() { return ACHandler::TickCountMeasuresSleep(); }
inline bool tc14_fn() { return ACHandler::QpcNoopUnderLimit(); }
inline bool tc15_fn() { return ACHandler::QpcMeasuresSleep(); }
inline bool tc16_fn() { return ACHandler::RdtscNoopUnderLimit(); }
inline bool tc17_fn() { return ACHandler::LocalTimeNoopUnderLimit(); }
inline bool tc18_fn() { return ACHandler::DebuggerStatusStrings(); }

inline TestCase tc12 { tc12_fn, "AC tick noop",          "noop under 100ms",
	"1) Time an empty function through CheckForTickCount (GetTickCount).",
	"Elapsed time is under 100 ms." };
inline TestCase tc13 { tc13_fn, "AC tick sleep(50)",     "measured in [30, limit)",
	"1) Time a 50 ms sleep through CheckForTickCount (GetTickCount, ~15 ms granularity).",
	"Measured time is in [30 ms, MAX_TIME_TO_DO_FUNC_CALL)." };
inline TestCase tc14 { tc14_fn, "AC QPC noop",           "noop under 100ms",
	"1) Time an empty function through CheckForQPC (QueryPerformanceCounter).",
	"Elapsed time is under 100 ms." };
inline TestCase tc15 { tc15_fn, "AC QPC sleep(50)",      "measured in [40, limit)",
	"1) Time a 50 ms sleep through CheckForQPC (QueryPerformanceCounter).",
	"Measured time is in [40 ms, MAX_TIME_TO_DO_FUNC_CALL)." };
inline TestCase tc16 { tc16_fn, "AC RDTSC noop",         "under MAX_ALLOWED_CYCLES",
	"1) Time an empty function through CheckForRDTSC (cycle counter).",
	"Cycle delta is below AntiDbg::MAX_ALLOWED_CYCLES." };
inline TestCase tc17 { tc17_fn, "AC LocalTime noop",     "noop under 100ms",
	"1) Time an empty function through CheckForLocalTime (GetLocalTime).",
	"Elapsed time is under 100 ms." };
inline TestCase tc18 { tc18_fn, "AC dbg status strings", "enum to string mapping",
	"1) Set g_hChildState to each ChildState (UNKNOWN/ALIVE/DEAD/ERR), reading GetDebuggerStatus() each time. 2) Restore the saved state.",
	"Each enum maps to its string: UNKNOWN, ALIVE, DEAD, ERROR." };

// ANTI CHEAT: memory patcher and misc
inline bool tc19_fn() { return ACHandler::ScanPatchKnownExport(); }
inline bool tc20_fn() { return ACHandler::ScanPatchBogusExportIsNull(); }
inline bool tc21_fn() { return ACHandler::TimingConstantsSane(); }
inline bool tc22_fn() { return ACHandler::VpnStubCallable(); }

inline TestCase tc19 { tc19_fn, "AC ScanPatch known", "NtReadVirtualMemory found",
	"1) Call MemoryPatcher::ScanPatch(\"NtReadVirtualMemory\").",
	"Returns a non-null address (the export resolves and is processed)." };
inline TestCase tc20 { tc20_fn, "AC ScanPatch bogus", "unknown export gives nullptr",
	"1) Call MemoryPatcher::ScanPatch with a non-existent export name.",
	"Returns nullptr." };
inline TestCase tc21 { tc21_fn, "AC timing consts",   "limits ordered sanely",
	"1) Read the anti-debug timing constants.",
	"MAX_TIME_TO_DO_FUNC_CALL is in (0, MAX_TIME_TO_SLEEP) and MAX_TIME_TO_ATTACH_DEBUGGER > 0." };
inline TestCase tc22 { tc22_fn, "AC VPN callable",    "stub returns without crash",
	"1) Call VPN::IsUsingVPN() (currently a stub).",
	"Call returns without crashing." };

// PROCESS HOOKER (ProcessHooker SDK): math
inline bool tc100_fn() { return PHHandler::MemoryNopConstantIs0x90(); }
inline bool tc101_fn() { return PHHandler::Vec3ConstructsAndRuns(); }
inline bool tc102_fn() { return PHHandler::Vec3NormalizeRuns(); }
inline bool tc103_fn() { return PHHandler::Vec3CalcAngleRuns(); }

inline TestCase tc100{ tc100_fn, "PH NOP constant",   "Memory::NOP == 0x90",
	"1) Read the Memory::NOP compile-time constant.",
	"Equals 0x90." };
inline TestCase tc101{ tc101_fn, "PH Vec3 ops run",   "ctor + operators no crash",
	"1) Construct two Vec3s. 2) Run operator +, -, *, += and -=.",
	"All operators execute without crashing (Vec3 exposes no accessors to assert values)." };
inline TestCase tc102{ tc102_fn, "PH Vec3 normalize", "clamp path runs",
	"1) Build a Vec3 with out-of-range pitch/yaw. 2) Call Normalize().",
	"The clamp path runs without crashing." };
inline TestCase tc103{ tc103_fn, "PH Vec3 calc angle","angle calc runs",
	"1) Call Vec3::CalcAngle(src, dst) with sample vectors.",
	"The angle calculation runs without crashing." };

// PROCESS HOOKER: memory helpers
inline bool tc104_fn() { return PHHandler::GetModuleBaseMatchesWinApi(); }
inline bool tc105_fn() { return PHHandler::GetModuleBaseBogusIsZero(); }
inline bool tc106_fn() { return PHHandler::GetNtHeadersValidSignature(); }
inline bool tc107_fn() { return PHHandler::GetNtHeadersNullIsNull(); }
inline bool tc108_fn() { return PHHandler::NopFillsWith0x90(); }
inline bool tc109_fn() { return PHHandler::PatchCopiesBytes(); }

inline TestCase tc104{ tc104_fn, "PH GetModuleBase",   "matches GetModuleHandle",
	"1) Call Memory::GetModuleBase(\"kernel32.dll\"). 2) Compare against GetModuleHandleA.",
	"Non-zero and equal to the Win32 module handle." };
inline TestCase tc105{ tc105_fn, "PH module bogus",    "unknown module -> 0",
	"1) Call Memory::GetModuleBase with a non-existent module name.",
	"Returns 0." };
inline TestCase tc106{ tc106_fn, "PH GetNTHeaders",    "PE signature valid",
	"1) Call Memory::GetNTHeaders on kernel32's base. 2) Read the Signature field.",
	"Signature equals IMAGE_NT_SIGNATURE (\"PE\\0\\0\")." };
inline TestCase tc107{ tc107_fn, "PH NTHeaders null",  "null module -> nullptr",
	"1) Call Memory::GetNTHeaders(nullptr).",
	"Returns nullptr." };
inline TestCase tc108{ tc108_fn, "PH Nop fills 0x90",  "buffer all 0x90",
	"1) Fill a byte buffer with junk. 2) Call Memory::Nop over it. 3) Inspect every byte.",
	"Every byte is 0x90." };
inline TestCase tc109{ tc109_fn, "PH Patch copies",    "dst equals src",
	"1) Call Memory::Patch copying a known src buffer into a dst buffer. 2) memcmp them.",
	"dst matches src byte-for-byte." };

// PROCESS HOOKER: pattern scan (pure)
inline bool tc110_fn() { return PHHandler::PatternToBytesBasic(); }
inline bool tc111_fn() { return PHHandler::PatternToBytesWildcardMixed(); }
inline bool tc112_fn() { return PHHandler::PatternToBytesEmpty(); }
inline bool tc113_fn() { return PHHandler::FindDmaResolvesOneLevel(); }
inline bool tc114_fn() { return PHHandler::FindDmaResolvesTwoLevel(); }

inline TestCase tc110{ tc110_fn, "PH pattern bytes",   "48 8B 05 -> 3 bytes",
	"1) Call PatternToBytes(\"48 8B 05\").",
	"Returns {0x48, 0x8B, 0x05}." };
inline TestCase tc111{ tc111_fn, "PH pattern wildcard","? and ?? -> -1",
	"1) Call PatternToBytes(\"48 ? 8B ?? 90\").",
	"Returns {0x48, -1, 0x8B, -1, 0x90} (each wildcard becomes -1)." };
inline TestCase tc112{ tc112_fn, "PH pattern empty",   "empty -> no bytes",
	"1) Call PatternToBytes(\"\").",
	"Returns an empty vector." };
inline TestCase tc113{ tc113_fn, "PH DMA one level",   "single deref resolves",
	"1) Build mid -> leaf pointers on the stack. 2) Call FindDMAAddy(&mid, {0}).",
	"Resolves to the address of leaf." };
inline TestCase tc114{ tc114_fn, "PH DMA two level",   "chained deref resolves",
	"1) Build mid -> leaf. 2) Call FindDMAAddy(&mid, {0, 0}) (two dereferences).",
	"Resolves to the leaf value (0xDEAD)." };

// PROCESS HOOKER: string helpers
inline bool tc115_fn() { return PHHandler::HelperAsciiRoundTrip(); }
inline bool tc116_fn() { return PHHandler::HelperUnicodeRoundTrip(); }
inline bool tc117_fn() { return PHHandler::HelperEmptyRoundTrip(); }

inline TestCase tc115{ tc115_fn, "PH str ascii",       "utf8<->wide round trip",
	"1) str2wstr then wstr2str on an ASCII string.",
	"Round-trips back to the original string." };
inline TestCase tc116{ tc116_fn, "PH str unicode",     "cafe accent round trip",
	"1) Round-trip a UTF-8 'cafe' with an accented (multi-byte) character.",
	"Wide form has length 4 and round-trips back exactly." };
inline TestCase tc117{ tc117_fn, "PH str empty",       "empty round trip",
	"1) Convert an empty narrow string and an empty wide string.",
	"Both conversions yield empty output." };

// LOADER: export resolver against this process
inline bool tc200_fn() { return LDHandler::ResolvesKnownExport(); }
inline bool tc201_fn() { return LDHandler::ResolvedAddressMatchesWinApi(); }
inline bool tc202_fn() { return LDHandler::BogusExportReturnsNull(); }
inline bool tc203_fn() { return LDHandler::BogusModuleReturnsNull(); }

inline TestCase tc200{ tc200_fn, "LD resolve export",  "kernel32!GetProcAddress",
	"1) Call GetProcAddressEx(self, \"kernel32.dll\", \"GetProcAddress\").",
	"Returns a non-null address." };
inline TestCase tc201{ tc201_fn, "LD matches WinAPI",  "same addr as ::GetProcAddr",
	"1) Resolve the export via the Loader. 2) Compare to the real ::GetProcAddress.",
	"The Loader-resolved address equals the Win32 one." };
inline TestCase tc202{ tc202_fn, "LD bogus export",    "unknown export -> null",
	"1) Resolve a non-existent export from kernel32.",
	"Returns null." };
inline TestCase tc203{ tc203_fn, "LD bogus module",    "unknown module -> null",
	"1) Resolve an export from a non-existent module.",
	"Returns null." };
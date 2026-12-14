#pragma once
#include "../Shared/Data.h"
#include "../ServiceManager/Services.h"
// [1000, 1999] is reserved for SMOKE
// 1000-1099 anti cheat, 1100-1199 cheat engine, 1200-1299 loader

// ANTI CHEAT: process lifecycle
inline bool tc1000_fn() { return ACHandler::ProcDetectsSpawnedChild(); }
inline bool tc1001_fn() { return ACHandler::ProcDetectsChildExit(); }

inline TestCase tc1000{ tc1000_fn, "AC proc spawn detected", "spawned child is listed",
	"1) Spawn a windowless ping process. 2) Refresh the process list. 3) Search for the child's PID. 4) Kill the child.",
	"The spawned child's PID appears in the refreshed list." };
inline TestCase tc1001{ tc1001_fn, "AC proc exit detected",  "killed child disappears",
	"1) Spawn then immediately kill a ping process. 2) Refresh the process list. 3) Search for the dead PID.",
	"The killed child's PID is absent from the refreshed list." };

// ANTI CHEAT: threads
inline bool tc1002_fn() { return ACHandler::HideThreadApplied(); }
inline bool tc1003_fn() { return ACHandler::RunThreadExExecutes(); }

inline TestCase tc1002{ tc1002_fn, "AC hide thread", "ThreadHideFromDebugger set",
	"1) Start a gated thread via RunHideThreadDebugger. 2) Query NtQueryInformationThread for ThreadHideFromDebugger. 3) Release and join the thread.",
	"The thread reports the hide-from-debugger flag set." };
inline TestCase tc1003{ tc1003_fn, "AC RunThreadEx", "thread body executes",
	"1) Start a thread via RunThreadEx that sets a flag. 2) Wait for it. 3) Check the flag.",
	"The thread ran to completion and set its flag." };

// ANTI CHEAT: anti-debug flow
inline bool tc1004_fn() { return ACHandler::DebuggerDispatchAllMethods(); }
inline bool tc1005_fn() { return ACHandler::GameTickWithinLimitTick(); }
inline bool tc1006_fn() { return ACHandler::GameTickWithinLimitQpc(); }
inline bool tc1007_fn() { return ACHandler::ChildProcInertWithoutChild(); }

inline TestCase tc1004{ tc1004_fn, "AC timing dispatch",  "all 4 methods measure sleep",
	"1) Call CheckForDebugger on a 50 ms sleep via each method (TICK_COUNT, LOCAL_TIME, QPC, RDTSC).",
	"Every method returns a non-zero measured duration." };
inline TestCase tc1005{ tc1005_fn, "AC game tick (tick)", "800ms tick inside limit",
	"1) Run Game::Run (sleeps ~800 ms) through CheckForDebugger with TICK_COUNT.",
	"Measured tick is in [700 ms, MAX_TIME_TO_DO_FUNC_CALL)." };
inline TestCase tc1006{ tc1006_fn, "AC game tick (QPC)",  "800ms tick inside limit",
	"1) Run Game::Run through CheckForDebugger with QPC.",
	"Measured tick is in [700 ms, MAX_TIME_TO_DO_FUNC_CALL)." };
inline TestCase tc1007{ tc1007_fn, "AC childproc inert",  "no child, no exit, no change",
	"1) With no child attached, call WaitForChildAttach(50), ValidateAliveChild and EnsureDebuggingOccurs. 2) Restore state.",
	"WaitForChildAttach is false, nothing exits the process, and state stays UNKNOWN." };

// ANTI CHEAT: memory patcher
inline bool tc1008_fn() { return ACHandler::PatchTargetsAllResolve(); }
inline bool tc1009_fn() { return ACHandler::PatchAllLeavesNtdllIntact(); }

inline TestCase tc1008{ tc1008_fn, "AC patch targets",   "all 13 exports resolve",
	"1) Call ScanPatch for each of the 13 protected ntdll names (unwind fallback covers RtlTimeFieldsToTime).",
	"Every protected target resolves (non-null)." };
inline TestCase tc1009{ tc1009_fn, "AC PatchAll intact", "ntdll bytes unchanged",
	"1) Snapshot NtReadVirtualMemory's bytes. 2) Run PatchAll(). 3) Snapshot again and compare.",
	"On a clean system the bytes are unchanged (no false restore)." };

// ANTI CHEAT: screenshot
inline bool tc1010_fn() { return ACHandler::ScreenshotSaveBmpWritesFile(); }
inline bool tc1011_fn() { return ACHandler::ScreenshotNoWindowFailsCleanly(); }

inline TestCase tc1010{ tc1010_fn, "AC BMP written",       "valid header and size",
	"1) SaveBmp a 4x4 pixel buffer to a temp file. 2) Reopen it and read the header + size. 3) Delete the file.",
	"File starts with \"BM\" and its size equals headers + pixel data." };
inline TestCase tc1011{ tc1011_fn, "AC screenshot no wnd", "returns false, no crash",
	"1) Call TakeScreenshot while the target window title is the unset placeholder.",
	"Returns false cleanly, without crashing." };

// ANTI CHEAT: server
inline bool tc1012_fn() { return ACHandler::ServerAcceptsValidJson(); }
inline bool tc1013_fn() { return ACHandler::ServerRejectsMalformedJson(); }

inline TestCase tc1012{ tc1012_fn, "AC server valid JSON", "POST returns 200",
	"1) Start the local HTTP listener. 2) POST a well-formed JSON payload to it.",
	"Server responds with PAYLOAD_SENT (200)." };
inline TestCase tc1013{ tc1013_fn, "AC server bad JSON",   "POST returns 400",
	"1) Ensure the listener is up. 2) POST a malformed JSON body.",
	"Server responds with PAYLOAD_MALFORMED (400)." };

// PROCESS HOOKER (ProcessHooker): live module + file + DLL flows
inline bool tc1100_fn() { return PHHandler::Vec3AddIsCommutativeShape(); }
inline bool tc1101_fn() { return PHHandler::ScanFindsMzAtModuleBase(); }
inline bool tc1102_fn() { return PHHandler::ScanWildcardMatchesBase(); }
inline bool tc1103_fn() { return PHHandler::ScanBogusModuleIsZero(); }
inline bool tc1104_fn() { return PHHandler::GetProcIdFindsSelf(); }
inline bool tc1105_fn() { return PHHandler::GetProcIdBogusIsZero(); }
inline bool tc1106_fn() { return PHHandler::LoggerWritesEntry(); }
inline bool tc1107_fn() { return PHHandler::DllImageIsValidX64Dll(); }
inline bool tc1108_fn() { return PHHandler::DllInjectsIntoProcess(); }

inline TestCase tc1100{ tc1100_fn, "PH Vec3 pipeline",   "chained ops run",
	"1) Build two Vec3s and chain a + b and b + a.",
	"The chained math executes without crashing." };
inline TestCase tc1101{ tc1101_fn, "PH scan MZ",         "pattern hits module base",
	"1) Scan kernel32 for the signature \"4D 5A\" (the \"MZ\" at every PE's start). 2) Compare the hit to GetModuleBase.",
	"The scan hits exactly the module base." };
inline TestCase tc1102{ tc1102_fn, "PH scan wildcard",   "wildcard hits base",
	"1) Scan kernel32 for \"4D ??\" (second byte wildcarded).",
	"The scan still hits the module base." };
inline TestCase tc1103{ tc1103_fn, "PH scan bogus mod",  "unknown module -> 0",
	"1) Scan a non-existent module for any signature.",
	"Returns 0." };
inline TestCase tc1104{ tc1104_fn, "PH GetProcId self",  "finds own PID by name",
	"1) Call Memory::GetProcId with this process's own exe name.",
	"Returns a PID equal to GetCurrentProcessId()." };
inline TestCase tc1105{ tc1105_fn, "PH GetProcId bogus", "unknown process -> 0",
	"1) Call Memory::GetProcId with a non-existent process name.",
	"Returns 0." };
inline TestCase tc1106{ tc1106_fn, "PH Logger writes",   "entry + level on disk",
	"1) SetFileName to a temp path. 2) Log a marker at WARNING. 3) Close. 4) Reopen the file and read it. 5) Delete it.",
	"File contains the marker text and the \"WARNING\" level." };
inline TestCase tc1107{ tc1107_fn, "PH DLL image valid", "loadable x64 DLL image",
	"1) LoadLibraryEx ProcessHooker.dll with DONT_RESOLVE_DLL_REFERENCES (no DllMain). 2) Read its NT headers. 3) Free it.",
	"Valid PE signature, IMAGE_FILE_DLL characteristic, machine = AMD64." };
inline TestCase tc1108{ tc1108_fn, "PH DLL injects",     "mapped into live process",
	"1) Spawn a throwaway process. 2) VirtualAllocEx + WriteProcessMemory the DLL path. 3) CreateRemoteThread on LoadLibraryW. 4) Snapshot the target's modules. 5) Terminate it.",
	"ProcessHooker.dll appears in the target process's module list." };

// PROCESS HOOKER: obfuscation (in-process, real assertions)
inline bool tc1109_fn() { return PHHandler::SpoofReturnChangesReturnAddress(); }
inline bool tc1110_fn() { return PHHandler::SpoofReturnLandsInValidModule(); }
inline bool tc1111_fn() { return PHHandler::SpoofReturnIsStableAcrossCalls(); }
inline bool tc1112_fn() { return PHHandler::PolymorphicMutatesFunction(); }

inline TestCase tc1109{ tc1109_fn, "PH spoof changes ret", "callee sees new return",
	"1) Record _ReturnAddress() from a callee invoked directly. 2) Record it again when invoked via SpoofRet::Run. 3) Compare.",
	"The spoofed return address differs from the real one." };
inline TestCase tc1110{ tc1110_fn, "PH spoof in module",   "spoofed ret is module-backed",
	"1) Invoke a callee via SpoofRet::Run and capture its observed return address. 2) Check it with IsInValidMemoryRegion.",
	"The spoofed return address is backed by a real loaded module." };
inline TestCase tc1111{ tc1111_fn, "PH spoof stable",      "spoof target deterministic",
	"1) Invoke via SpoofRet::Run twice, capturing the observed return address each time.",
	"Both calls observe the same (fixed trampoline) address." };
inline TestCase tc1112{ tc1112_fn, "PH polymorph mutates", "engine rewrites bytes",
	"1) Hash a target function's bytes. 2) Run CPolymorphic via SafeMutate (SEH-guarded). 3) Re-hash. (Code is not re-executed.)",
	"Mutation completes without faulting and the byte-hash changes." };

// LOADER: full export-table walk against this process
inline bool tc1200_fn() { return LDHandler::ResolvedAddressMatchesWinApi(); }
inline bool tc1201_fn() { return LDHandler::BogusModuleReturnsNull(); }

inline TestCase tc1200{ tc1200_fn, "LD export walk",   "parsed addr matches WinAPI",
	"1) Resolve kernel32!GetProcAddress via GetProcAddressEx (full PE export-table walk over ReadProcessMemory). 2) Compare to ::GetProcAddress.",
	"The parsed address matches the Win32 one." };
inline TestCase tc1201{ tc1201_fn, "LD missing module","walk handles absent module",
	"1) Run the export walk against a non-existent module.",
	"Resolver returns null without faulting." };
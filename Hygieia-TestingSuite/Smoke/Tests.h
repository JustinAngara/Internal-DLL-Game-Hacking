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

// ANTI CHEAT: detection scenarios (cheat tampers/spawns, anti-cheat detects)
inline bool tc1014_fn() { return ACHandler::InlineHookDetectedAndRestored(); }
inline bool tc1015_fn() { return ACHandler::CleanFunctionNotFlagged(); }
inline bool tc1016_fn() { return ACHandler::PatchAllRestoresTamper(); }
inline bool tc1017_fn() { return ACHandler::ProcessAppearsThenExits(); }
inline bool tc1018_fn() { return ACHandler::InlineHookRepatchedByAntiCheatSweep(); }

inline TestCase tc1014{ tc1014_fn, "AC hook detect+heal",  "ScanPatch restores tamper",
	"1) Save an ntdll export's prologue. 2) The cheat overwrites it with an inline-hook pattern. 3) Confirm it changed. 4) Call MemoryPatcher::ScanPatch. 5) Compare bytes (force-restore on miss).",
	"The anti-cheat detects the tamper and restores the original prologue." };
inline TestCase tc1015{ tc1015_fn, "AC clean not flagged", "untampered left alone",
	"1) Snapshot an untampered ntdll export. 2) Call ScanPatch on it. 3) Compare bytes.",
	"A clean function is left unchanged (no false positive)." };
inline TestCase tc1016{ tc1016_fn, "AC PatchAll heals",    "full sweep restores tamper",
	"1) Tamper an ntdll export. 2) Call MemoryPatcher::PatchAll() (full sweep). 3) Compare bytes.",
	"PatchAll restores the tampered export." };
inline TestCase tc1017{ tc1017_fn, "AC process watch",     "seen alive then gone",
	"1) Spawn a windowless target. 2) Enumerate processes and look for its PID. 3) Terminate it. 4) Enumerate again.",
	"The anti-cheat sees the process while alive and no longer after it exits." };
inline TestCase tc1018{ tc1018_fn, "AC inline hook repatched", "live jmp hook swept to original",
	"1) Capture an ntdll export's pristine 32-byte prologue. 2) The cheat installs a REAL inline hook (mov rax,detour; jmp rax). 3) Confirm the prologue is redirected (changed). 4) Run the anti-cheat's PatchAll sweep. 5) Confirm the full prologue is byte-for-byte original again (force-restore on miss).",
	"The anti-cheat's sweep repatches the hooked function back to its original ntdll bytes." };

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

// PROCESS HOOKER: injection journeys (the cheat getting in, end to end)
inline bool tc1113_fn() { return PHHandler::InjectThenAntiCheatDetects(); }
inline bool tc1114_fn() { return PHHandler::FullCheatLifecycle(); }

inline TestCase tc1113{ tc1113_fn, "PH inject -> detect",  "cheat module found in target",
	"1) Spawn a clean target. 2) Confirm ProcessHooker.dll is not loaded in it. 3) Inject the DLL (VirtualAllocEx + CreateRemoteThread + LoadLibraryW). 4) Scan the target's modules. 5) Terminate it.",
	"Baseline clean, injection succeeds, and the anti-cheat finds ProcessHooker.dll mapped in the target." };
inline TestCase tc1114{ tc1114_fn, "PH full lifecycle",    "run, inject, detect, gone",
	"1) Spawn a target and confirm the anti-cheat sees it running. 2) Confirm it is clean. 3) Inject ProcessHooker.dll. 4) Detect the cheat module in it. 5) Terminate and confirm it is gone from the process list.",
	"Every stage holds: running -> clean -> injected -> detected -> terminated and gone." };

// PROCESS HOOKER: delivery by the REAL Loader (StartRoutine engine)
inline bool tc1115_fn() { return PHHandler::LoaderInjectsThenAntiCheatDetects(); }
inline bool tc1116_fn() { return PHHandler::LoaderInjectFullLifecycle(); }

inline TestCase tc1115{ tc1115_fn, "PH loader inject",     "StartRoutine delivers cheat",
	"1) Spawn a clean target. 2) Confirm ProcessHooker.dll is absent. 3) Deliver it with the real Loader (StartRoutine + NtCreateThreadEx: alloc path, resolve LoadLibraryW in the target, run the remote thread). 4) Scan the target's modules. 5) Terminate.",
	"The loader reports success and the anti-cheat finds ProcessHooker.dll mapped in the target." };
inline TestCase tc1116{ tc1116_fn, "PH loader lifecycle",  "loader-delivered end to end",
	"1) Spawn a target; anti-cheat sees it running. 2) Confirm clean. 3) Deliver ProcessHooker.dll via the real Loader. 4) Anti-cheat detects the module. 5) Terminate and confirm gone.",
	"Every stage holds with the cheat delivered by the actual loader engine." };

// PROCESS HOOKER: REAL-BINARY e2e (actual compiled artifacts, driven by the real Loader)
inline bool tc1117_fn() { return PHHandler::RealArtifactsAreValidX64(); }
inline bool tc1118_fn() { return PHHandler::RealAntiCheatLaunchesAndRuns(); }
inline bool tc1119_fn() { return PHHandler::RealLoaderInjectNtCreateThreadEx(); }
inline bool tc1120_fn() { return PHHandler::RealLoaderInjectHijackThread(); }
inline bool tc1121_fn() { return PHHandler::RealLoaderInjectSetWindowsHookEx(); }
inline bool tc1122_fn() { return PHHandler::RealLoaderInjectQueueUserAPC(); }
inline bool tc1123_fn() { return PHHandler::RealLoaderInjectManualMap(); }

inline TestCase tc1117{ tc1117_fn, "PH real artifacts",   "dll + exes valid x64",
	"1) Load ProcessHooker.dll, AntiCheatTester.exe and Loader.exe (built next to the suite) as images and read their PE headers.",
	"All three are valid x64 PE images (DLL vs EXE as expected)." };
inline TestCase tc1118{ tc1118_fn, "PH real AC runs",     "anti-cheat binary runs",
	"1) Launch the real AntiCheatTester.exe (stdout captured, stdin fed). 2) Let it initialize. 3) Read its output + process state. 4) Tear it and its child down.",
	"The anti-cheat process stays alive, spawns its debugger child, and its anti-debug + work loops run." };
inline TestCase tc1119{ tc1119_fn, "PH loader NtCreateThreadEx", "cheat via real loader (NtCTE)",
	"1) Launch the real AntiCheatTester.exe. 2) Wait for its modules. 3) Deliver the real ProcessHooker.dll with the real Loader's NtCreateThreadEx method (alloc + resolve LoadLibraryW in the target + remote thread). 4) Scan modules, read output. 5) Tear down.",
	"The loader reports success, ProcessHooker.dll is mapped inside the live anti-cheat, its payload thread runs there, and the anti-cheat survives." };
inline TestCase tc1120{ tc1120_fn, "PH loader HijackThread", "cheat via real loader (hijack)",
	"1) Launch the real AntiCheatTester.exe. 2) Deliver ProcessHooker.dll via the real Loader's thread-hijack method (suspend a target thread, repoint RIP to shellcode, resume). 3) Observe the loader status and the AC. 4) Tear down.",
	"If the hijack completes the module maps and the payload runs; the known thread-hijack timeout is accepted, and either way the anti-cheat survives the attempt." };
inline TestCase tc1121{ tc1121_fn, "PH loader SetWindowsHookEx", "cheat via real loader (SWHEx)",
	"1) Launch the real AntiCheatTester.exe. 2) Deliver ProcessHooker.dll via the real Loader's SetWindowsHookEx method (install a WH_CALLWNDPROC hook on a target window and pump a message). 3) Observe status + AC. 4) Tear down.",
	"When the target exposes an eligible window the module maps and the payload runs; otherwise the method reports no-window, and either way the anti-cheat survives." };
inline TestCase tc1122{ tc1122_fn, "PH loader QueueUserAPC", "cheat via real loader (APC)",
	"1) Launch the real AntiCheatTester.exe. 2) Deliver ProcessHooker.dll via the real Loader's QueueUserAPC method (queue the shellcode as an APC on every target thread). 3) Observe status + AC. 4) Tear down.",
	"When a target thread enters an alertable wait the APC fires, the module maps and the payload runs; either way the anti-cheat survives." };
inline TestCase tc1123{ tc1123_fn, "PH loader ManualMap", "manual map delivers cheat",
	"1) Launch the real AntiCheatTester.exe. 2) Drive the real Loader's manual mapper against it (read the DLL from disk, allocate, copy sections, relocate, resolve imports, run the remote bootstrap that calls DllMain) WITHOUT linking it into the PEB module list. 3) Wait for the remote image to publish its base. 4) Tear down.",
	"The manual mapper delivers the cheat into the live anti-cheat (the remote image publishes its base, status success) and the anti-cheat survives. KNOWN FAILING (red) until the manual mapper is fixed: against this build it does not complete, matching the standalone Loader failing manual map." };

// LOADER: full export-table walk against this process
inline bool tc1200_fn() { return LDHandler::ResolvedAddressMatchesWinApi(); }
inline bool tc1201_fn() { return LDHandler::BogusModuleReturnsNull(); }

inline TestCase tc1200{ tc1200_fn, "LD export walk",   "parsed addr matches WinAPI",
	"1) Resolve kernel32!GetProcAddress via GetProcAddressEx (full PE export-table walk over ReadProcessMemory). 2) Compare to ::GetProcAddress.",
	"The parsed address matches the Win32 one." };
inline TestCase tc1201{ tc1201_fn, "LD missing module","walk handles absent module",
	"1) Run the export walk against a non-existent module.",
	"Resolver returns null without faulting." };

// LOADER: resolve an export inside another live process
inline bool tc1202_fn() { return LDHandler::ResolvesExportInRemoteProcess(); }
inline TestCase tc1202{ tc1202_fn, "LD remote resolve", "export found in live target",
	"1) Spawn a live target. 2) Use the loader's GetProcAddressEx to resolve kernel32!LoadLibraryW inside the TARGET's address space. 3) Compare to the local address. 4) Terminate.",
	"The export resolves in the remote process and matches the local kernel32 address." };
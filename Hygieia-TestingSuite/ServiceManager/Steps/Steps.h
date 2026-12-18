#pragma once
//============================================================================
// Steps -- the reusable test step library.
//
// Service handlers (ACHandler / PHHandler / LDHandler) compose these small,
// well-named primitives into scenarios instead of duplicating orchestration.
// Each step wraps ONE real product call from the correct library:
//
//   Process / Injection / Hook  -> AntiCheat + Win32 (process + cheat "getting in")
//   Loader                      -> LoaderLib  (StartRoutine engine, GetProcAddressEx)
//   Bin                         -> the real compiled artifacts next to TestSuite.exe
//   Obf                         -> CheatBaseObf (SpoofRet)
//   Mem / Pattern / Str / Vec   -> CheatBaseSdk (the ProcessHooker SDK)
//   Timing/Thread/Feature/Log/Patcher -> AntiCheatLib (AntiDbg, Detections, Logger, MemoryPatcher)
//
// One header for the whole library; the implementations live in the matching
// <Name>Steps.cpp next to this file. Each area is its own namespace under Steps.
//============================================================================
#include <Windows.h>
#include <string>
#include <vector>
#include <cstdint>

namespace Steps
{
	//------------------------------------------------------------------ orchestration
	// Process-level building blocks shared by any service (every Spawn has a Kill).
	namespace Process
	{
		bool SpawnThrowaway(PROCESS_INFORMATION& pi);       // windowless short-lived host we own
		void Kill(PROCESS_INFORMATION& pi);                 // terminate + close it

		// Wait until the target finished early init and its module list is readable
		// (a freshly spawned process lists no modules for ~tens of ms, which breaks
		// any cross-process export walk / injection).
		bool WaitUntilModulesReady(DWORD pid, DWORD timeoutMs = 3000);

		bool AntiCheatSeesPid(DWORD pid);                   // product process list contains PID?
		bool HasModule(DWORD pid, const wchar_t* moduleName); // module mapped inside process?
	}

	// The cheat "getting in" via classic LoadLibrary injection.
	namespace Injection
	{
		std::wstring DllPathNextToSelf();                   // ProcessHooker.dll beside the test exe
		bool Inject(HANDLE hProc, const std::wstring& dllPath); // write path + CreateRemoteThread(LoadLibraryW)
	}

	// Drive the REAL Loader (its StartRoutine engine + cross-process export resolver).
	namespace Loader
	{
		// Mirrors the loader's LAUNCH_METHOD order (NtCreateThreadEx is the reliable one).
		enum Method
		{
			NtCreateThreadEx = 0,
			HijackThread     = 1,
			SetWindowsHookEx = 2,
			QueueUserAPC     = 3,
			ManualMap        = 4
		};

		// Allocate + write the DLL path, resolve kernel32!LoadLibraryW in the target
		// via the loader's own resolver, and run StartRoutine with the given method.
		// Returns the loader status (0 == SR_ERR_SUCCESS); the remote handle, when
		// wanted, comes back through remoteHandleOut.
		DWORD Inject(HANDLE hProc, const std::wstring& dllPath,
		             Method m = NtCreateThreadEx, UINT_PTR* remoteHandleOut = nullptr);

		bool  InjectOk(HANDLE hProc, const std::wstring& dllPath);   // NtCreateThreadEx + success
		void* ResolveExportInTarget(HANDLE hProc, const wchar_t* moduleName, const char* procName);
	}

	// Inline-hook tamper + heal. The cheat side writes a hook pattern over a
	// prologue; the anti-cheat side (Patcher) is expected to detect and restore it.
	namespace Hook
	{
		BYTE* NtdllExport(const char* name);                // resolve an ntdll export, or nullptr
		BYTE* TamperExport(const char* name, BYTE orig[8]); // save 8 prologue bytes, write a jmp
		bool  Changed(const BYTE* fn, const BYTE orig[8]);  // do the first 8 bytes now differ?
		void  ForceRestore(BYTE* fn, const BYTE orig[8]);   // last-resort: never leave ntdll patched

		// Faithful inline-hook helpers over a 32-byte prologue window (the same width
		// MemoryPatcher restores). Install a REAL redirecting hook, not an 8-byte
		// scribble, so the hook->sweep->heal e2e exercises an actual detour shape.
		BYTE*       CapturePrologue(const char* name, BYTE out[32]); // resolve + snapshot 32 bytes
		bool        InstallInlineHook(BYTE* fn, const void* detour); // mov rax,detour; jmp rax (abs jmp)
		bool        PrologueChanged(const BYTE* fn, const BYTE ref[32]);
		void        RestorePrologue(BYTE* fn, const BYTE ref[32]);   // last-resort full-window restore
		const void* DummyDetour();                                   // valid, never-executed jump target
	}

	//------------------------------------------------------------------ real binaries
	// Drive the ACTUAL compiled artifacts next to TestSuite.exe -- no in-process
	// abstractions -- for real-binary e2e (launch AntiCheatTester.exe, inject the
	// real ProcessHooker.dll, optionally via the real Loader).
	namespace Bin
	{
		std::wstring PathNextToSelf(const wchar_t* fileName);   // a file beside the running test exe
		bool ValidImage(const std::wstring& path, bool needDll); // valid x64 PE? needDll = DLL vs EXE

		// A launched AntiCheatTester.exe with its console captured and stdin fed.
		struct AcProc
		{
			PROCESS_INFORMATION pi{};
			HANDLE stdoutFile = nullptr;
			HANDLE stdinWrite = nullptr;
			std::wstring outFile;
			bool ok = false;
		};

		AcProc      LaunchAntiCheat();            // stdout -> temp file, stdin -> pipe (no cin.get() deadlock)
		void        Feed(AcProc& p);              // push newlines so its game loop keeps moving
		std::string ReadOutput(const AcProc& p);  // whatever it has printed so far
		bool        Alive(const AcProc& p);       // still running?
		int         CountByName(const wchar_t* imageName); // AC spawns a child copy
		void        Teardown(AcProc& p);          // terminate, close handles, kill lingering child

		// Result of driving the REAL Loader to inject the REAL ProcessHooker.dll into
		// a freshly launched AntiCheatTester.exe using one of the loader's methods.
		struct LoaderRun
		{
			bool  launched   = false;        // the anti-cheat binary actually started
			DWORD status     = 0xFFFFFFFF;   // loader status (0 == success)
			bool  mapped     = false;        // ProcessHooker.dll present in the target's module list
			bool  payloadRan = false;        // the cheat payload ("bang") printed inside the AC (best-effort)
			bool  survived   = false;        // the anti-cheat was still alive afterwards
		};

		// Launch the real AntiCheatTester.exe, then inject the real ProcessHooker.dll
		// into it with the real Loader. `method` mirrors Loader::Method. ManualMap is
		// dispatched to the loader's real manual mapper with our DLL path (its own
		// SR_ManualMap uses a hard-coded path, so it is bypassed). Runs on a watchdog
		// thread so a blocking method cannot wedge the suite; always tears down.
		LoaderRun RunLoaderInjection(int method);
	}

	//------------------------------------------------------------------ obfuscation (cheat)
	// ProcessHooker's SpoofRet return-address spoofing (CheatBaseObf).
	namespace Obf
	{
		uintptr_t SpoofedReturnAddress();        // return address the spoofed callee observed
		bool      IsModuleBacked(uintptr_t addr);// the cheat's own "is this a real module" heuristic
	}

	//------------------------------------------------------------------ ProcessHooker SDK
	// Wrappers over the ProcessHooker SDK Memory module (CheatBaseSdk).
	namespace Mem
	{
		int       NopConstant();                                       // Memory::NOP
		uintptr_t ModuleBase(const char* moduleName);                  // Memory::GetModuleBase
		PIMAGE_NT_HEADERS NtHeaders(void* moduleBase);                 // Memory::GetNTHeaders
		DWORD     ProcId(const wchar_t* exeName);                      // Memory::GetProcId
		void      NopFill(BYTE* dst, unsigned int size);               // Memory::Nop
		void      PatchBytes(BYTE* dst, BYTE* src, unsigned int size); // Memory::Patch
	}

	// Wrappers over the ProcessHooker SDK PatternScan module (CheatBaseSdk).
	namespace Pattern
	{
		std::vector<int> ToBytes(const char* pattern);                          // PatternScan::PatternToBytes
		uintptr_t        Scan(const char* moduleName, const char* signature);   // PatternScan::Scan
		uintptr_t        FindChain(uintptr_t base, const std::vector<unsigned int>& offsets); // FindDMAAddy
	}

	// Wrappers over the ProcessHooker SDK string helpers (CheatBaseSdk).
	namespace Str
	{
		std::wstring ToWide(const std::string& s);     // Helper::str2wstr
		std::string  ToNarrow(const std::wstring& w);  // Helper::wstr2str
		bool         RoundTrips(const std::string& s); // narrow -> wide -> narrow == s
	}

	// Exercises of the ProcessHooker SDK Vec3 math (header-only). Vec3 has no
	// accessors, so these confirm the inline paths link and run without crashing.
	// (Named Vec to avoid shadowing the product's global Math namespace.)
	namespace Vec
	{
		bool RunVec3Ops();    // ctor + + - * += -=
		bool RunNormalize();  // clamp path
		bool RunCalcAngle();  // angle calc
	}

	//------------------------------------------------------------------ AntiCheat modules
	// Wrappers over the AntiCheat AntiDbg timing checks (AntiCheatLib).
	namespace Timing
	{
		enum Method { TickCount = 0, LocalTime = 1, QPC = 2, RDTSC = 3 }; // mirrors AntiDbg::AntiDbgMethod

		DWORD64 MeasureNoop(Method m);          // time an empty function
		DWORD64 MeasureSleep(Method m, int ms); // time a sleep of `ms`
		DWORD64 MaxAllowedCycles();             // AntiDbg::MAX_ALLOWED_CYCLES

		// Set g_hChildState to `childState`, read the status string, then restore.
		// UNKNOWN=0, ALIVE=1, DEAD=2, ERR=3.
		std::string DebuggerStatusFor(int childState);
	}

	// Wrappers over the AntiCheat AntiDbg threading helpers (AntiCheatLib).
	namespace Thread
	{
		bool RunThreadCompletes();  // RunThreadEx runs a body to completion
		bool HiddenThreadFlagSet(); // RunHideThreadDebugger sets ThreadHideFromDebugger
	}

	// Exercises of the AntiCheat Feature / Detections module (AntiCheatLib).
	namespace Feature
	{
		bool DefaultIsUnflagged(); // default Feature: unflagged, default name
		bool SettersRoundTrip();   // set name/desc/flag, read back
		bool FlagToggles();        // false -> true -> false
		bool PopulateAddsTwo();    // Detections::PopulateFeatures adds 2, 2nd flagged
	}

	// Wrappers over the AntiCheat Logger bucket registry (AntiCheatLib).
	namespace Log
	{
		bool RegisterThenGet(const std::string& name);      // register -> retrievable
		bool UnknownIsNull(const std::string& name);        // unregistered -> nullptr
		bool RegisterIsIdempotent(const std::string& name); // re-register keeps pointer
		bool ReadyFlagRoundTrip(const std::string& name);   // default off, settable
	}

	// Wrappers over the AntiCheat MemoryPatcher detector (AntiCheatLib). Pairs with
	// Hook: Hook tampers, Patcher detects and heals.
	namespace Patcher
	{
		void* Scan(const char* ntdllExport); // MemoryPatcher::ScanPatch (detect + restore one)
		void  SweepAll();                     // MemoryPatcher::PatchAll (detect + restore the list)
	}
}

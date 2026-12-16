#pragma once
#include "../ServiceManager.h"

// Thin abstraction over the cheat base (ProcessHooker / CheatCodeBase). Tests
// go through here instead of reaching into the module directly, so a test case
// stays one line.
//
// Two layers are covered:
//   * SDK units (math, memory, pattern scan, string helpers, logger) are linked
//     statically via CheatBaseSdk and exercised as plain function calls.
//   * The injectable artifact (ProcessHooker.dll) is validated as a loadable
//     image and, in a throwaway process, actually injected and confirmed mapped.
namespace PHHandler
{
	// math (header-only, inline)
	bool Vec3ConstructsAndRuns();
	bool Vec3AddIsCommutativeShape();
	bool Vec3NormalizeRuns();
	bool Vec3CalcAngleRuns();

	// memory
	bool MemoryNopConstantIs0x90();
	bool GetModuleBaseMatchesWinApi();
	bool GetModuleBaseBogusIsZero();
	bool GetProcIdFindsSelf();
	bool GetProcIdBogusIsZero();
	bool GetNtHeadersValidSignature();
	bool GetNtHeadersNullIsNull();
	bool NopFillsWith0x90();
	bool PatchCopiesBytes();

	// pattern scan
	bool PatternToBytesBasic();
	bool PatternToBytesWildcardMixed();
	bool PatternToBytesEmpty();
	bool ScanFindsMzAtModuleBase();
	bool ScanWildcardMatchesBase();
	bool ScanBogusModuleIsZero();
	bool FindDmaResolvesOneLevel();
	bool FindDmaResolvesTwoLevel();

	// string helpers
	bool HelperAsciiRoundTrip();
	bool HelperUnicodeRoundTrip();
	bool HelperEmptyRoundTrip();

	// logger
	bool LoggerWritesEntry();

	// ProcessHooker.dll artifact
	bool DllImageIsValidX64Dll();   // maps the image WITHOUT running DllMain
	bool DllInjectsIntoProcess();   // real LoadLibrary injection into a throwaway process

	// cheat journeys (composed from the reusable steps) -- owned by ProcessHooker
	// because the behaviour under test is the cheat getting in / being observable
	bool InjectThenAntiCheatDetects();
	bool FullCheatLifecycle();

	// cheat journeys driven by the REAL Loader (StartRoutine injection engine)
	bool LoaderInjectsThenAntiCheatDetects();
	bool LoaderInjectFullLifecycle();

	// obfuscation (exercised in-process, with real assertions)
	bool SpoofReturnChangesReturnAddress();  // callee sees a rewritten return address
	bool SpoofReturnLandsInValidModule();    // spoofed return looks module-backed
	bool SpoofReturnIsStableAcrossCalls();   // spoof target is deterministic
	bool PolymorphicMutatesFunction();       // engine rewrites a function's bytes

	// REAL-BINARY e2e -- drive the actual compiled artifacts (no abstractions):
	// launch AntiCheatTester.exe, inject the real ProcessHooker.dll into it with
	// the real Loader engine.
	bool RealArtifactsAreValidX64();         // dll + both exes are valid x64 images
	bool RealAntiCheatLaunchesAndRuns();     // the anti-cheat binary runs and anti-debugs
	bool RealCheatInjectsIntoAntiCheat();    // headline: real cheat via loader (NtCreateThreadEx)

	// one per loader injection method -- each launches the real anti-cheat and
	// delivers the real cheat with that method of the real Loader's StartRoutine.
	bool RealLoaderInjectNtCreateThreadEx();
	bool RealLoaderInjectHijackThread();
	bool RealLoaderInjectSetWindowsHookEx();
	bool RealLoaderInjectQueueUserAPC();
	bool RealLoaderInjectManualMap();
}

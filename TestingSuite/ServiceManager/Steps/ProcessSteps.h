#pragma once
#include <Windows.h>

// Reusable process-level steps shared by any service's tests. These are the
// building blocks the handlers compose into scenarios; keep them small and
// side-effect-honest (every Spawn has a matching Kill).
namespace Steps { namespace Process
{
	// Launch a windowless, short-lived host process we fully own.
	bool SpawnThrowaway(PROCESS_INFORMATION& pi);

	// Terminate and close a process started by SpawnThrowaway.
	void Kill(PROCESS_INFORMATION& pi);

	// Wait until the target has finished early init and its module list is
	// readable (kernel32 present). A freshly spawned process lists no modules
	// for ~tens of ms, which breaks any cross-process export walk / injection.
	bool WaitUntilModulesReady(DWORD pid, DWORD timeoutMs = 3000);

	// Anti-cheat enumeration: does the product's process list contain this PID?
	bool AntiCheatSeesPid(DWORD pid);

	// Anti-cheat module scan: is this module mapped inside the given process?
	bool HasModule(DWORD pid, const wchar_t* moduleName);
}}

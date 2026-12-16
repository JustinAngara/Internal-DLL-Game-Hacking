#include "LoaderHandler.h"
#include "../Steps/Steps.h"
#include <Windows.h>
#include "../../../Hermes-Loader/ShellCode/GetProcAddress.h"

// All checks target this process, so GetProcAddressEx's ReadProcessMemory
// reads our own address space.
static void* ResolveSelf(const TCHAR* mod, const char* proc)
{
	return GetProcAddressEx(GetCurrentProcess(), mod, proc);
}

bool LDHandler::ResolvesKnownExport()
{
	return ResolveSelf(TEXT("kernel32.dll"), "GetProcAddress") != nullptr;
}

bool LDHandler::ResolvedAddressMatchesWinApi()
{
	void* viaLoader = ResolveSelf(TEXT("kernel32.dll"), "GetProcAddress");
	void* viaWinApi = reinterpret_cast<void*>(
		::GetProcAddress(GetModuleHandleW(L"kernel32.dll"), "GetProcAddress"));
	return viaLoader != nullptr && viaLoader == viaWinApi;
}

bool LDHandler::BogusExportReturnsNull()
{
	return ResolveSelf(TEXT("kernel32.dll"), "ThisExportDoesNotExist") == nullptr;
}

bool LDHandler::BogusModuleReturnsNull()
{
	return ResolveSelf(TEXT("this_module_does_not_exist.dll"), "GetProcAddress") == nullptr;
}

// e2e: spawn a live target and resolve an export inside IT (not ourselves) via
// the loader's cross-process export walk, then confirm it matches the real one.
bool LDHandler::ResolvesExportInRemoteProcess()
{
	PROCESS_INFORMATION pi;
	if (!Steps::Process::SpawnThrowaway(pi)) return false;
	if (!Steps::Process::WaitUntilModulesReady(pi.dwProcessId)) { Steps::Process::Kill(pi); return false; }

	void* inTarget = Steps::Loader::ResolveExportInTarget(pi.hProcess, L"kernel32.dll", "LoadLibraryW");
	void* local    = reinterpret_cast<void*>(
		::GetProcAddress(GetModuleHandleW(L"kernel32.dll"), "LoadLibraryW"));

	Steps::Process::Kill(pi);

	// kernel32 is shared at the same base across the session, so the target's
	// export address equals ours
	return inTarget != nullptr && inTarget == local;
}

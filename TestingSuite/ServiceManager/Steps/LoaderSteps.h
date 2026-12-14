#pragma once
#include <Windows.h>
#include <string>

// Reusable steps that drive the REAL Loader (its StartRoutine injection engine
// and its cross-process export resolver), so journeys exercise the actual
// loader rather than a hand-rolled CreateRemoteThread.
namespace Steps { namespace Loader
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
	// Returns the loader's status code (0 == SR_ERR_SUCCESS). The remote module
	// handle, when wanted, comes back through remoteHandleOut.
	DWORD Inject(HANDLE hProc, const std::wstring& dllPath,
	             Method m = NtCreateThreadEx, UINT_PTR* remoteHandleOut = nullptr);

	// Convenience: inject via NtCreateThreadEx and report success.
	bool InjectOk(HANDLE hProc, const std::wstring& dllPath);

	// The loader's cross-process export resolver (walks the target's export table).
	void* ResolveExportInTarget(HANDLE hProc, const wchar_t* moduleName, const char* procName);
}}

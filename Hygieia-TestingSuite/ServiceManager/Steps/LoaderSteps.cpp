#include "Steps.h"

// the real loader engine (StartRoutine) + its resolver (GetProcAddressEx)
#include "../../../Hermes-Loader/ShellCode/StartRoutine.h"

DWORD Steps::Loader::Inject(HANDLE hProc, const std::wstring& dllPath,
                            Method m, UINT_PTR* remoteHandleOut)
{
	const SIZE_T len = (dllPath.size() + 1) * sizeof(wchar_t);
	void* pArg = VirtualAllocEx(hProc, nullptr, len, MEM_COMMIT | MEM_RESERVE, PAGE_EXECUTE_READWRITE);
	if (!pArg) return 0xE0000001;

	DWORD dwErr = 0xE0000002;
	if (WriteProcessMemory(hProc, pArg, dllPath.c_str(), len, nullptr))
	{
		// resolve LoadLibraryW in the target via the loader's own export walk
		auto routine = reinterpret_cast<f_Routine*>(
			GetProcAddressEx(hProc, TEXT("kernel32.dll"), "LoadLibraryW"));
		if (routine)
		{
			UINT_PTR remoteRet = 0; DWORD lastErr = 0;
			dwErr = StartRoutine(hProc, routine, pArg, static_cast<LAUNCH_METHOD>(m), lastErr, remoteRet);
			if (remoteHandleOut) *remoteHandleOut = remoteRet;
		}
		else dwErr = 0xE0000003;
	}

	// QueueUserAPC frees pArg on its own schedule; everything else frees here
	if (static_cast<LAUNCH_METHOD>(m) != LM_QueueUserAPC)
		VirtualFreeEx(hProc, pArg, 0, MEM_RELEASE);

	return dwErr;
}

bool Steps::Loader::InjectOk(HANDLE hProc, const std::wstring& dllPath)
{
	return Inject(hProc, dllPath, NtCreateThreadEx, nullptr) == 0;   // SR_ERR_SUCCESS
}

void* Steps::Loader::ResolveExportInTarget(HANDLE hProc, const wchar_t* moduleName, const char* procName)
{
	return GetProcAddressEx(hProc, moduleName, procName);
}

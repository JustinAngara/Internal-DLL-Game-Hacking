#include "InjectionSteps.h"

std::wstring Steps::Injection::DllPathNextToSelf()
{
	wchar_t path[MAX_PATH]{};
	GetModuleFileNameW(nullptr, path, MAX_PATH);
	std::wstring s = path;
	size_t slash = s.find_last_of(L"\\/");
	return (slash == std::wstring::npos ? L"" : s.substr(0, slash + 1)) + L"ProcessHooker.dll";
}

bool Steps::Injection::Inject(HANDLE hProc, const std::wstring& dllPath)
{
	const SIZE_T bytes = (dllPath.size() + 1) * sizeof(wchar_t);
	void* remote = VirtualAllocEx(hProc, nullptr, bytes, MEM_COMMIT | MEM_RESERVE, PAGE_READWRITE);
	if (!remote) return false;

	bool ok = false;
	if (WriteProcessMemory(hProc, remote, dllPath.c_str(), bytes, nullptr))
	{
		auto loadLib = reinterpret_cast<LPTHREAD_START_ROUTINE>(
			GetProcAddress(GetModuleHandleW(L"kernel32.dll"), "LoadLibraryW"));
		HANDLE rt = loadLib
			? CreateRemoteThread(hProc, nullptr, 0, loadLib, remote, 0, nullptr)
			: nullptr;
		if (rt)
		{
			WaitForSingleObject(rt, 5000);   // LoadLibraryW returns once DllMain returns
			CloseHandle(rt);
			ok = true;
		}
	}
	VirtualFreeEx(hProc, remote, 0, MEM_RELEASE);
	return ok;
}

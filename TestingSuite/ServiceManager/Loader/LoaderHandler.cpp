#include "LoaderHandler.h"
#include <Windows.h>
#include "../../../Loader/ShellCode/GetProcAddress.h"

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

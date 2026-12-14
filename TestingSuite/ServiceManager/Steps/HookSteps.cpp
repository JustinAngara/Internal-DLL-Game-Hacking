#include "HookSteps.h"
#include <cstring>

BYTE* Steps::Hook::NtdllExport(const char* name)
{
	return reinterpret_cast<BYTE*>(GetProcAddress(GetModuleHandleW(L"ntdll.dll"), name));
}

BYTE* Steps::Hook::TamperExport(const char* name, BYTE orig[8])
{
	BYTE* f = NtdllExport(name);
	if (!f) return nullptr;
	memcpy(orig, f, 8);

	DWORD oldProt = 0;
	if (!VirtualProtect(f, 8, PAGE_EXECUTE_READWRITE, &oldProt)) return nullptr;
	const BYTE hook[8] = { 0xE9, 0x11, 0x22, 0x33, 0x44, 0x90, 0x90, 0x90 };
	memcpy(f, hook, 8);
	VirtualProtect(f, 8, oldProt, &oldProt);
	return f;
}

bool Steps::Hook::Changed(const BYTE* fn, const BYTE orig[8])
{
	return memcmp(fn, orig, 8) != 0;
}

void Steps::Hook::ForceRestore(BYTE* fn, const BYTE orig[8])
{
	DWORD oldProt = 0;
	if (VirtualProtect(fn, 8, PAGE_EXECUTE_READWRITE, &oldProt))
	{
		memcpy(fn, orig, 8);
		VirtualProtect(fn, 8, oldProt, &oldProt);
	}
}

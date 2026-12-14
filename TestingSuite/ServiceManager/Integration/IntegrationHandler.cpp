#include "IntegrationHandler.h"

#include <Windows.h>
#include <intrin.h>
#include <cstdint>
#include <cstring>

// ProcessHooker obfuscation (CheatBaseObf)
#include "../../../CheatCodeBase/src/Obfuscation/SpoofReturnAddress/SpoofRet.h"
#include "../../../CheatCodeBase/src/sdk/Test/Test.h"

// AntiCheat MemoryPatcher. Forward-declared for the same reason ACHandler does:
// MemoryPatcher.h defines a non-inline global array that breaks a second include.
namespace MemoryPatcher { PVOID ScanPatch(LPCSTR funcName); void PatchAll(); }

#pragma intrinsic(_ReturnAddress)

// Overwrite the first bytes of an ntdll export with an inline-hook-style patch
// (E9 jmp + padding), then restore protection. Returns the export address and
// fills orig[8] with the pre-tamper bytes. Picks exports the suite never calls.
static BYTE* TamperExport(const char* fn, BYTE orig[8])
{
	BYTE* f = reinterpret_cast<BYTE*>(GetProcAddress(GetModuleHandleW(L"ntdll.dll"), fn));
	if (!f) return nullptr;
	memcpy(orig, f, 8);

	DWORD oldProt = 0;
	if (!VirtualProtect(f, 8, PAGE_EXECUTE_READWRITE, &oldProt)) return nullptr;
	const BYTE hook[8] = { 0xE9, 0x11, 0x22, 0x33, 0x44, 0x90, 0x90, 0x90 };
	memcpy(f, hook, 8);
	VirtualProtect(f, 8, oldProt, &oldProt);
	return f;
}

// Last-resort restore so a failed detector never leaves ntdll patched.
static void ForceRestore(BYTE* f, const BYTE orig[8])
{
	DWORD oldProt = 0;
	if (VirtualProtect(f, 8, PAGE_EXECUTE_READWRITE, &oldProt))
	{
		memcpy(f, orig, 8);
		VirtualProtect(f, 8, oldProt, &oldProt);
	}
}

bool IntegHandler::InlineHookDetectedAndRestored()
{
	BYTE orig[8];
	BYTE* f = TamperExport("NtQueueApcThread", orig);
	if (!f) return false;

	const bool tampered = memcmp(f, orig, 8) != 0;
	MemoryPatcher::ScanPatch("NtQueueApcThread");   // anti-cheat detects + restores
	const bool restored = memcmp(f, orig, 8) == 0;

	if (!restored) ForceRestore(f, orig);
	return tampered && restored;
}

bool IntegHandler::CleanFunctionLeftIntact()
{
	BYTE* f = reinterpret_cast<BYTE*>(GetProcAddress(GetModuleHandleW(L"ntdll.dll"), "NtSetSystemInformation"));
	if (!f) return false;

	BYTE before[8]; memcpy(before, f, 8);
	MemoryPatcher::ScanPatch("NtSetSystemInformation");   // nothing tampered -> no change
	return memcmp(f, before, 8) == 0;
}

bool IntegHandler::PatchAllRestoresTamper()
{
	BYTE orig[8];
	BYTE* f = TamperExport("NtSetSystemInformation", orig);
	if (!f) return false;

	const bool tampered = memcmp(f, orig, 8) != 0;
	MemoryPatcher::PatchAll();                      // sweeps the whole protect list
	const bool restored = memcmp(f, orig, 8) == 0;

	if (!restored) ForceRestore(f, orig);
	return tampered && restored;
}

static volatile uintptr_t g_integRet = 0;
static void IntegRecordRet() { g_integRet = reinterpret_cast<uintptr_t>(_ReturnAddress()); }

bool IntegHandler::SpoofedReturnDefeatsModuleScan()
{
	g_integRet = 0;
	SpoofRet s; s.Run(IntegRecordRet);
	// the cheat wins this one: the spoofed return address the callee exposes is
	// backed by a real module, so a naive "return must be module-backed" check passes
	return g_integRet != 0 && Test::Utils::IsInValidMemoryRegion(g_integRet);
}

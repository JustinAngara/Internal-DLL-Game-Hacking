#include "Steps.h"
#include <cstring>
#include <cstdint>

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

// ---- faithful inline-hook helpers (32-byte prologue window) --------------------

// A valid address for a test hook to target. It is NEVER executed: the e2e installs
// the hook bytes and lets the anti-cheat heal them -- it does not call the hooked
// export (re-entering a mutated ntdll syscall stub would be unsafe). It only has to
// be a real code address so the installed hook is byte-faithful.
static void __stdcall HookLandingPad() { /* intentionally empty */ }

const void* Steps::Hook::DummyDetour()
{
	return reinterpret_cast<const void*>(&HookLandingPad);
}

BYTE* Steps::Hook::CapturePrologue(const char* name, BYTE out[32])
{
	BYTE* f = NtdllExport(name);
	if (!f) return nullptr;
	memcpy(out, f, 32);
	return f;
}

bool Steps::Hook::InstallInlineHook(BYTE* fn, const void* detour)
{
	if (!fn) return false;

	// mov rax, imm64 ; jmp rax  ->  48 B8 <8-byte addr> FF E0  (12 bytes).
	// This is the classic absolute inline hook a cheat uses to redirect an export,
	// not a filler scribble -- it actually points execution at `detour`.
	BYTE patch[12] = { 0x48, 0xB8, 0,0,0,0,0,0,0,0, 0xFF, 0xE0 };
	uint64_t addr = reinterpret_cast<uint64_t>(detour);
	memcpy(patch + 2, &addr, sizeof(addr));

	DWORD oldProt = 0;
	if (!VirtualProtect(fn, sizeof(patch), PAGE_EXECUTE_READWRITE, &oldProt)) return false;
	memcpy(fn, patch, sizeof(patch));
	VirtualProtect(fn, sizeof(patch), oldProt, &oldProt);
	return true;
}

bool Steps::Hook::PrologueChanged(const BYTE* fn, const BYTE ref[32])
{
	return memcmp(fn, ref, 32) != 0;
}

void Steps::Hook::RestorePrologue(BYTE* fn, const BYTE ref[32])
{
	DWORD oldProt = 0;
	if (VirtualProtect(fn, 32, PAGE_EXECUTE_READWRITE, &oldProt))
	{
		memcpy(fn, ref, 32);
		VirtualProtect(fn, 32, oldProt, &oldProt);
	}
}

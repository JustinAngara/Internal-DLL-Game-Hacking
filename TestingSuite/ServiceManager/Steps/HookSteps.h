#pragma once
#include <Windows.h>

// Reusable hook-tamper steps. The cheat side writes an inline-hook pattern over
// a function prologue; the anti-cheat side (MemoryPatcher) is expected to heal
// it. Tests compose these with the detector to form a scenario.
namespace Steps { namespace Hook
{
	// Resolve an ntdll export's address, or nullptr.
	BYTE* NtdllExport(const char* name);

	// Save the first 8 prologue bytes into orig[8], then overwrite them with an
	// inline-hook pattern (E9 jmp + padding). Returns the function address, or
	// nullptr on failure. Pick exports the suite never calls.
	BYTE* TamperExport(const char* name, BYTE orig[8]);

	// Do the current first-8 bytes differ from the saved original?
	bool Changed(const BYTE* fn, const BYTE orig[8]);

	// Last-resort restore so a missed detection never leaves ntdll patched.
	void ForceRestore(BYTE* fn, const BYTE orig[8]);
}}

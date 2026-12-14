#pragma once
#include <Windows.h>

// Reusable wrappers over the AntiCheat MemoryPatcher detector (AntiCheatLib).
// Pairs with HookSteps: Hook tampers, Patcher detects and heals.
namespace Steps { namespace Patcher
{
	void* Scan(const char* ntdllExport);   // MemoryPatcher::ScanPatch (detect + restore one)
	void  SweepAll();                       // MemoryPatcher::PatchAll (detect + restore the list)
}}

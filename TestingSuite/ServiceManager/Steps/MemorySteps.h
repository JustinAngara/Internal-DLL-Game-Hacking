#pragma once
#include <Windows.h>
#include <cstdint>

// Reusable wrappers over the ProcessHooker SDK Memory module (CheatBaseSdk).
namespace Steps { namespace Mem
{
	int       NopConstant();                                  // Memory::NOP
	uintptr_t ModuleBase(const char* moduleName);             // Memory::GetModuleBase
	PIMAGE_NT_HEADERS NtHeaders(void* moduleBase);            // Memory::GetNTHeaders
	DWORD     ProcId(const wchar_t* exeName);                 // Memory::GetProcId
	void      NopFill(BYTE* dst, unsigned int size);          // Memory::Nop
	void      PatchBytes(BYTE* dst, BYTE* src, unsigned int size); // Memory::Patch
}}

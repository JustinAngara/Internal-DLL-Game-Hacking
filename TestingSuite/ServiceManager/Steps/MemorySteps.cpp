#include "MemorySteps.h"
#include "../../../CheatCodeBase/src/sdk/Memory/Memory.h"

int       Steps::Mem::NopConstant()                       { return Memory::NOP; }
uintptr_t Steps::Mem::ModuleBase(const char* m)           { return Memory::GetModuleBase(m); }
PIMAGE_NT_HEADERS Steps::Mem::NtHeaders(void* base)       { return Memory::GetNTHeaders(base); }
DWORD     Steps::Mem::ProcId(const wchar_t* exe)          { return Memory::GetProcId(exe); }
void      Steps::Mem::NopFill(BYTE* d, unsigned int n)    { Memory::Nop(d, n); }
void      Steps::Mem::PatchBytes(BYTE* d, BYTE* s, unsigned int n) { Memory::Patch(d, s, n); }

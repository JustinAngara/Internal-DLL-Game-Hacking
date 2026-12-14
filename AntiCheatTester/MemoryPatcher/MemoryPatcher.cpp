#include "MemoryPatcher.h"
#include <Windows.h>

// Fallback compare size for functions that carry no unwind info, so their exact
// bounds can't be read from the exception table. Wide enough to cover a common
// inline hook / trampoline prologue (e.g. mov rax, imm64; jmp rax is 12 bytes).
static constexpr DWORD kPrologueScanBytes = 32;

struct ModuleGuard
{
    HMODULE hModule;
    ModuleGuard(HMODULE h) : hModule(h) {}
    ~ModuleGuard() { if (hModule) FreeLibrary(hModule); }
};

PVOID MemoryPatcher::ScanPatch(LPCSTR funcName)
{
#ifdef _WIN64
    HMODULE ntdll = GetModuleHandleW(L"ntdll.dll");   // live, possibly hooked
    if (!ntdll) return nullptr;
    PBYTE liveBase = (PBYTE)ntdll;

    auto hookedFunc = (PBYTE)GetProcAddress(ntdll, funcName);
    if (!hookedFunc) return nullptr;

    // only integrity-check functions that live inside ntdll's image (skip forwarders)
    auto dos = (PIMAGE_DOS_HEADER)liveBase;
    auto nt  = (PIMAGE_NT_HEADERS)(liveBase + dos->e_lfanew);
    if (hookedFunc < liveBase || hookedFunc >= liveBase + nt->OptionalHeader.SizeOfImage)
        return nullptr;
    const DWORD rva = (DWORD)(hookedFunc - liveBase);

    // Read a PRISTINE copy of the prologue straight from ntdll.dll on disk.
    // ntdll is a KnownDll, so EVERY LoadLibrary variant (including
    // DONT_RESOLVE_DLL_REFERENCES / AS_IMAGE_RESOURCE) hands back the same
    // already-mapped, possibly-hooked image at the same base -- the file is the
    // only independent source of truth. We compare the prologue window, where
    // inline hooks and detours are placed.
    wchar_t path[MAX_PATH] = { 0 };
    UINT ndir = GetSystemDirectoryW(path, MAX_PATH);
    if (ndir == 0 || ndir >= MAX_PATH) return nullptr;
    wcscat_s(path, MAX_PATH, L"\\ntdll.dll");

    HANDLE hFile = CreateFileW(path, GENERIC_READ, FILE_SHARE_READ, nullptr,
        OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, nullptr);
    if (hFile == INVALID_HANDLE_VALUE) return nullptr;

    BYTE  original[kPrologueScanBytes];
    const DWORD cmpLen = kPrologueScanBytes;
    bool haveOriginal = false;

    try
    {
        // headers + section table fit in the first pages
        BYTE  hdr[0x2000];
        DWORD got = 0;
        if (ReadFile(hFile, hdr, sizeof(hdr), &got, nullptr) && got >= 0x200)
        {
            auto fdos = (PIMAGE_DOS_HEADER)hdr;
            auto fnt  = (PIMAGE_NT_HEADERS)(hdr + fdos->e_lfanew);
            auto fsec = IMAGE_FIRST_SECTION(fnt);

            // translate the live RVA to a raw file offset via the section table
            DWORD fileOff = 0; bool found = false;
            for (WORD i = 0; i < fnt->FileHeader.NumberOfSections; ++i)
            {
                DWORD va = fsec[i].VirtualAddress;
                DWORD vs = fsec[i].Misc.VirtualSize;
                if (rva >= va && rva < va + vs)
                { fileOff = rva - va + fsec[i].PointerToRawData; found = true; break; }
            }

            if (found
                && SetFilePointer(hFile, fileOff, nullptr, FILE_BEGIN) != INVALID_SET_FILE_POINTER
                && ReadFile(hFile, original, cmpLen, &got, nullptr) && got == cmpLen)
            {
                haveOriginal = true;
            }
        }
    }
    catch (...)
    {
        haveOriginal = false;
    }

    CloseHandle(hFile);
    if (!haveOriginal) return nullptr;

    try
    {
        // any difference from the on-disk image is a tamper -> restore it
        if (RtlCompareMemory(hookedFunc, original, cmpLen) != cmpLen)
            RunPatch(hookedFunc, original, cmpLen);
    }
    catch (...)
    {
        return nullptr;
    }

    return hookedFunc;
#else
    (void)funcName;
    return nullptr;
#endif
}

size_t MemoryPatcher::RunPatch(PVOID hookedFunc, PVOID originalFunc, DWORD funcSize)
{
    DWORD oldprotect = 0;

    VirtualProtect(hookedFunc, funcSize, PAGE_EXECUTE_READWRITE, &oldprotect);
    RtlCopyMemory(hookedFunc, originalFunc, funcSize);

    size_t result = RtlCompareMemory(hookedFunc, originalFunc, funcSize);

   

    DWORD dummy = 0;
    VirtualProtect(hookedFunc, funcSize, oldprotect, &dummy);

    return result;
}

void MemoryPatcher::PatchAll()
{
    

    for (const char* funcName : functionsToPatch) 
    {
        ScanPatch(funcName);
    }
}
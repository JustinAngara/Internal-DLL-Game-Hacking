#include "UniversalHooker.h"
#include "../../ext/detours/detours.h"   


bool Hook::Attach(void* target, void* detour)
{
    if (m_hooked || !target || !detour) return false;

    m_original = target;
    m_detour   = detour;

    if (DetourTransactionBegin() != NO_ERROR)
    {
        m_original = m_detour = nullptr;
        return false;
    }
    DetourUpdateThread(GetCurrentThread());

    if (DetourAttach(&m_original, m_detour) != NO_ERROR)   // &m_original is PVOID*
    {
        DetourTransactionAbort();
        m_original = m_detour = nullptr;
        return false;
    }

    m_hooked = (DetourTransactionCommit() == NO_ERROR);
    if (!m_hooked) m_original = m_detour = nullptr;
    return m_hooked;
}

bool Hook::AttachByName(const wchar_t* module, const char* exportName, void* detour, bool loadModule)
{
    HMODULE h = GetModuleHandleW(module);
    if (!h && loadModule) h = LoadLibraryW(module);
    if (!h) return false;

    void* target = reinterpret_cast<void*>(GetProcAddress(h, exportName));
    return target ? Attach(target, detour) : false;
}

bool Hook::Detach()
{
    if (!m_hooked) return true;

    if (DetourTransactionBegin() != NO_ERROR) return false;
    DetourUpdateThread(GetCurrentThread());
    DetourDetach(&m_original, m_detour);

    const bool ok = (DetourTransactionCommit() == NO_ERROR);
    if (ok) { m_hooked = false; m_original = m_detour = nullptr; }
    return ok;
}
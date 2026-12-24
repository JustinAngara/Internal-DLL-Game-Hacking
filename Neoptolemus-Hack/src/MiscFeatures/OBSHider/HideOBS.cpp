#include "HideOBS.h"
#include <winuser.h>

using GWDAProc = decltype(&GetWindowDisplayAffinity);
TypedHook<GWDAProc> g_gwda;

HWND g_overlayHwnd = nullptr;   
void OBSHider::SetProtectedWindow(HWND hwnd) { g_overlayHwnd = hwnd; }

BOOL WINAPI HookedGWDA(HWND hwnd, DWORD* pdwAffinity)
{
    BOOL ok = g_gwda.Original()(hwnd, pdwAffinity);

    if (ok && pdwAffinity)
    {
        char buf[128];
        wsprintfA(buf, "[cheat] GWDA hwnd=%p true=0x%02lX -> 0x00\n",
                  hwnd, *pdwAffinity);
        OutputDebugStringA(buf);

        *pdwAffinity = WDA_NONE; // 0x0
    }

    return ok;
}

void OBSHider::Run()
{
    bool ok = g_gwda.AttachByName(L"user32.dll", "GetWindowDisplayAffinity", HookedGWDA);

    char buf[160];
    wsprintfA(buf, "[cheat] OBSHider::Run attach=%d hooked=%d original=%p target=%p\n",
              ok ? 1 : 0, g_gwda.IsHooked() ? 1 : 0, (void*)g_gwda.Original(),
              (void*)GetProcAddress(GetModuleHandleW(L"user32.dll"), "GetWindowDisplayAffinity"));
    OutputDebugStringA(buf);
}
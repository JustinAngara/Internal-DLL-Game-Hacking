#pragma once
#include <Windows.h>

class Hook
{
public:
    Hook() = default;
    ~Hook() { Detach(); }
    

    Hook(const Hook&)            = delete; // owns a live patch -> non-copyable
    Hook& operator=(const Hook&) = delete;

    bool Attach(void* target, void* detour);
    bool AttachByName(const wchar_t* module, const char* exportName,
        void* detour, bool loadModule = true);
    bool Detach();

    bool  IsHooked()    const { return m_hooked; }
    void* OriginalRaw() const { return m_original; } // trampoline -> real function

private:
    void* m_original = nullptr;  // becomes the trampoline after Attach
    void* m_detour   = nullptr;
    bool  m_hooked   = false;
};

template <typename T>
class TypedHook
{
public:
    bool Attach(T target, T detour)
    {
        return m_hook.Attach(reinterpret_cast<void*>(target),
            reinterpret_cast<void*>(detour));
    }

    bool AttachByName(const wchar_t* module, const char* exportName, T detour,
        bool loadModule = true)
    {
        return m_hook.AttachByName(module, exportName,
            reinterpret_cast<void*>(detour), loadModule);
    }

    bool Detach()         { return m_hook.Detach(); }
    bool IsHooked() const { return m_hook.IsHooked(); }

    T Original() const { return reinterpret_cast<T>(m_hook.OriginalRaw()); }

private:
    Hook m_hook;
};
#pragma once
#include <string>

// Public entry point for the Mercury injector -- the SINGLE source of truth for
// this signature. Callers (e.g. Hermes-Loader/Main.cpp) include this instead of the
// full "Mercury/Mercury.h", which would drag in Mercury/Globals.h, whose
// MANUAL_MAPPING_DATA / f_GetProcAddress collide with the legacy
// ManualMap/ManualMap.h types. This header pulls in no Windows or Mercury internals,
// so it is safe to include anywhere.
namespace Mercury
{
	int Run(const std::wstring& TARGET_PROCESS, const std::wstring& DLL_PATH);
}

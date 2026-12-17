#pragma once
#include "InjectorContext.h"
#include "ManualMap.h"
#include "ShellcodeHelper.h"
#include "Memory.h" 
#include "Cleanup.h"


#ifdef _DEBUG
#pragma comment(lib, "ext/Injectorv2.lib")
#else
#pragma comment(lib, "ext/Injectorv2.lib")
#endif

#include "Loader.h"
#include <Windows.h>
#include <tlhelp32.h>
#include <vector>
#include <string>
#include <fstream>

// entry point
namespace Mercury
{
	int Run(const std::wstring& TARGET_PROCESS, const std::wstring& DLL_PATH);
}
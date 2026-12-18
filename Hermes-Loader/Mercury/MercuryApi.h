#pragma once
#include <string>

namespace Mercury
{
	int Run(const std::wstring& TARGET_PROCESS, const std::wstring& DLL_PATH);

	int Run(unsigned long pid, const std::wstring& DLL_PATH);
}

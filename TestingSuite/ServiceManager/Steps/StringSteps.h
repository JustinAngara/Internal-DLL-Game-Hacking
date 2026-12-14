#pragma once
#include <string>

// Reusable wrappers over the ProcessHooker SDK string helpers (CheatBaseSdk).
namespace Steps { namespace Str
{
	std::wstring ToWide(const std::string& s);    // Helper::str2wstr
	std::string  ToNarrow(const std::wstring& w); // Helper::wstr2str
	bool         RoundTrips(const std::string& s);// narrow -> wide -> narrow == s
}}

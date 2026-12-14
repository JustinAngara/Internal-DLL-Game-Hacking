#include "StringSteps.h"
#include "../../../CheatCodeBase/src/sdk/Utils/Helper.h"

std::wstring Steps::Str::ToWide(const std::string& s)    { return Helper::str2wstr(s); }
std::string  Steps::Str::ToNarrow(const std::wstring& w) { return Helper::wstr2str(w); }
bool         Steps::Str::RoundTrips(const std::string& s){ return Helper::wstr2str(Helper::str2wstr(s)) == s; }

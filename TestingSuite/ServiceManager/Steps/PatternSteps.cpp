#include "PatternSteps.h"
#include "../../../CheatCodeBase/src/sdk/Memory/PatternScan.h"

std::vector<int> Steps::Pattern::ToBytes(const char* p)                 { return PatternScan::PatternToBytes(p); }
uintptr_t        Steps::Pattern::Scan(const char* m, const char* s)     { return PatternScan::Scan(m, s); }
uintptr_t        Steps::Pattern::FindChain(uintptr_t b, const std::vector<unsigned int>& o) { return PatternScan::FindDMAAddy(b, o); }

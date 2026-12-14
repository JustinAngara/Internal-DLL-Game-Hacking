#pragma once
#include <vector>
#include <cstdint>

// Reusable wrappers over the ProcessHooker SDK PatternScan module (CheatBaseSdk).
namespace Steps { namespace Pattern
{
	std::vector<int> ToBytes(const char* pattern);                          // PatternScan::PatternToBytes
	uintptr_t        Scan(const char* moduleName, const char* signature);   // PatternScan::Scan
	uintptr_t        FindChain(uintptr_t base, const std::vector<unsigned int>& offsets); // FindDMAAddy
}}

#include "ObfuscationSteps.h"

#include <Windows.h>
#include <intrin.h>
#include "../../../CheatCodeBase/src/Obfuscation/SpoofReturnAddress/SpoofRet.h"
#include "../../../CheatCodeBase/src/sdk/Test/Test.h"

#pragma intrinsic(_ReturnAddress)

namespace
{
	volatile uintptr_t g_seenRet = 0;
	void RecordRet() { g_seenRet = reinterpret_cast<uintptr_t>(_ReturnAddress()); }
}

uintptr_t Steps::Obf::SpoofedReturnAddress()
{
	g_seenRet = 0;
	SpoofRet s; s.Run(RecordRet);
	return g_seenRet;
}

bool Steps::Obf::IsModuleBacked(uintptr_t addr)
{
	return Test::Utils::IsInValidMemoryRegion(addr);
}

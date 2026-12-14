#pragma once
#include <cstdint>

// Reusable obfuscation steps (ProcessHooker's SpoofRet). Used by cheat tests to
// drive a return-address-spoofed call and inspect what the callee observed.
namespace Steps { namespace Obf
{
	// Invoke a callee through SpoofRet and return the return address it observed.
	uintptr_t SpoofedReturnAddress();

	// The cheat's own "is this address inside a real module" heuristic.
	bool IsModuleBacked(uintptr_t addr);
}}

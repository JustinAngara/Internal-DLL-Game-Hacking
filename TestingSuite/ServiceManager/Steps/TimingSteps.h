#pragma once
#include <Windows.h>
#include <string>

// Reusable wrappers over the AntiCheat AntiDbg timing checks (AntiCheatLib).
namespace Steps { namespace Timing
{
	// Mirrors AntiDbg::AntiDbgMethod order.
	enum Method { TickCount = 0, LocalTime = 1, QPC = 2, RDTSC = 3 };

	DWORD64 MeasureNoop(Method m);                 // time an empty function
	DWORD64 MeasureSleep(Method m, int ms);        // time a sleep of `ms`
	DWORD64 MaxAllowedCycles();                    // AntiDbg::MAX_ALLOWED_CYCLES

	// Set g_hChildState to `childState` (ChildState enum value), read the status
	// string, then restore. UNKNOWN=0, ALIVE=1, DEAD=2, ERR=3.
	std::string DebuggerStatusFor(int childState);
}}

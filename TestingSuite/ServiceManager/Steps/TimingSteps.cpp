#include "TimingSteps.h"
#include "../../../AntiCheatTester/AntiDbg/AntiDbg.h"

namespace
{
	void Noop() {}
	int  g_sleepMs = 0;
	void SleepFn() { Sleep(g_sleepMs); }
}

DWORD64 Steps::Timing::MeasureNoop(Method m)
{
	return AntiDbg::CheckForDebugger(Noop, static_cast<AntiDbg::AntiDbgMethod>(m));
}

DWORD64 Steps::Timing::MeasureSleep(Method m, int ms)
{
	g_sleepMs = ms;
	return AntiDbg::CheckForDebugger(SleepFn, static_cast<AntiDbg::AntiDbgMethod>(m));
}

DWORD64 Steps::Timing::MaxAllowedCycles()
{
	return AntiDbg::MAX_ALLOWED_CYCLES;
}

std::string Steps::Timing::DebuggerStatusFor(int childState)
{
	const ChildState saved = AntiDbg::g_hChildState;
	AntiDbg::g_hChildState = static_cast<ChildState>(childState);
	std::string s = AntiDbg::GetDebuggerStatus();
	AntiDbg::g_hChildState = saved;
	return s;
}

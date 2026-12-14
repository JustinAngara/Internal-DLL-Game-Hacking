#include "ThreadSteps.h"
#include <Windows.h>
#include <atomic>
#include "../../../AntiCheatTester/AntiDbg/AntiDbg.h"

namespace
{
	std::atomic<bool> g_ran{ false };
	DWORD WINAPI FlagThread(LPVOID) { g_ran = true; return 0; }

	HANDLE g_gate = nullptr;
	DWORD WINAPI GatedThread(LPVOID) { WaitForSingleObject(g_gate, 3000); return 0; }
}

bool Steps::Thread::RunThreadCompletes()
{
	g_ran = false;
	HANDLE h = AntiDbg::RunThreadEx(FlagThread);
	if (!h) return false;
	const bool finished = WaitForSingleObject(h, 2000) == WAIT_OBJECT_0;
	CloseHandle(h);
	return finished && g_ran;
}

bool Steps::Thread::HiddenThreadFlagSet()
{
	g_gate = CreateEventW(nullptr, TRUE, FALSE, nullptr);
	HANDLE h = AntiDbg::RunHideThreadDebugger(GatedThread);
	if (!h) { if (g_gate) CloseHandle(g_gate); return false; }

	auto query = reinterpret_cast<NtQueryInformationThread_t>(
		GetProcAddress(GetModuleHandleW(L"ntdll.dll"), "NtQueryInformationThread"));
	BOOLEAN hidden = FALSE; ULONG len = 0;
	const bool ok = query
		&& query(h, ThreadHideFromDebugger, &hidden, sizeof(hidden), &len) >= 0
		&& hidden;

	SetEvent(g_gate);
	WaitForSingleObject(h, 2000);
	CloseHandle(h);
	CloseHandle(g_gate);
	return ok;
}

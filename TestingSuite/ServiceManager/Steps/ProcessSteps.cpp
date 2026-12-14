#include "ProcessSteps.h"
#include <TlHelp32.h>

// the real anti-cheat process enumeration
#include "../../../AntiCheatTester/ProcessList/ProcessList.h"

bool Steps::Process::SpawnThrowaway(PROCESS_INFORMATION& pi)
{
	wchar_t cmd[] = L"cmd.exe /c ping -n 30 127.0.0.1 > nul";
	STARTUPINFOW si{}; si.cb = sizeof(si);
	pi = {};
	return CreateProcessW(nullptr, cmd, nullptr, nullptr, FALSE,
		CREATE_NO_WINDOW, nullptr, nullptr, &si, &pi) != FALSE;
}

void Steps::Process::Kill(PROCESS_INFORMATION& pi)
{
	TerminateProcess(pi.hProcess, 0);
	WaitForSingleObject(pi.hProcess, 3000);
	CloseHandle(pi.hThread);
	CloseHandle(pi.hProcess);
}

bool Steps::Process::WaitUntilModulesReady(DWORD pid, DWORD timeoutMs)
{
	const DWORD start = GetTickCount();
	for (;;)
	{
		if (HasModule(pid, L"kernel32.dll")) return true;
		if (GetTickCount() - start > timeoutMs)  return false;
		Sleep(15);
	}
}

bool Steps::Process::AntiCheatSeesPid(DWORD pid)
{
	Proc::procList.clear();
	Proc::ListOutProcs();
	for (auto& p : Proc::procList) if (p.second == pid) return true;
	return false;
}

bool Steps::Process::HasModule(DWORD pid, const wchar_t* moduleName)
{
	HANDLE snap = INVALID_HANDLE_VALUE;
	for (int tries = 0; tries < 10; ++tries)
	{
		snap = CreateToolhelp32Snapshot(TH32CS_SNAPMODULE | TH32CS_SNAPMODULE32, pid);
		if (snap != INVALID_HANDLE_VALUE) break;
		if (GetLastError() != ERROR_BAD_LENGTH) break;
	}
	if (snap == INVALID_HANDLE_VALUE) return false;

	MODULEENTRY32W me{}; me.dwSize = sizeof(me);
	bool found = false;
	if (Module32FirstW(snap, &me))
		do { if (_wcsicmp(me.szModule, moduleName) == 0) { found = true; break; } }
		while (Module32NextW(snap, &me));
	CloseHandle(snap);
	return found;
}

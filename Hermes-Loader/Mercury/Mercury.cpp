#include "Mercury.h"
#include <iostream>


std::wstring Loader::ExeDir()
{
	wchar_t path[MAX_PATH]{};
	GetModuleFileNameW(nullptr, path, MAX_PATH);
	std::wstring s = path;
	size_t slash = s.find_last_of(L"\\/");
	return slash == std::wstring::npos ? L"" : s.substr(0, slash + 1);
}

std::wstring currentDir = Loader::ExeDir();

DWORD GetProcessIdByName(const std::wstring& processName)
{
	DWORD  pid		 = 0;
	HANDLE hSnapshot = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);
	if (hSnapshot != INVALID_HANDLE_VALUE)
	{
		PROCESSENTRY32W pe32;
		pe32.dwSize = sizeof(PROCESSENTRY32W);
		if (Process32FirstW(hSnapshot, &pe32))
		{
			do
			{
				if (processName == pe32.szExeFile)
				{
					pid = pe32.th32ProcessID;
					break;
				}
			} while (Process32NextW(hSnapshot, &pe32));
		}
		CloseHandle(hSnapshot);
	}
	return pid;
}

std::vector<BYTE> LoadFileToBuffer(const std::wstring& path)
{
	std::ifstream file(path, std::ios::binary | std::ios::ate);
	if (!file) return {};

	std::streamsize size = file.tellg();
	file.seekg(0, std::ios::beg);

	std::vector<BYTE> buffer(size);
	if (file.read((char*)buffer.data(), size))
		return buffer;

	return {};
}

bool ManualMapHeadless(HANDLE hProcess, const std::vector<BYTE>& dllData)
{
	InjectorContext dummyCtx; 

	BYTE*			  pTargetBase = nullptr;
	IMAGE_NT_HEADERS* pNtHeaders  = nullptr;
	DWORD			  oldProtect  = 0;

	if (!Memory::AllocateAndWriteHeaders(dummyCtx, hProcess, dllData.data(), dllData.size(), pTargetBase, pNtHeaders, oldProtect))
		return false;

	if (!Memory::WriteSectionsToMemory(dummyCtx, hProcess, pTargetBase, dllData.data(), pNtHeaders))
	{
		VirtualFreeEx(hProcess, pTargetBase, 0, MEM_RELEASE);
		return false;
	}

	BYTE* pMappingDataAlloc = nullptr;

	if (!InjectionHelpers::PrepareMappingData(dummyCtx, hProcess, pTargetBase, true, DLL_PROCESS_ATTACH, nullptr, pMappingDataAlloc))
	{
		VirtualFreeEx(hProcess, pTargetBase, 0, MEM_RELEASE);
		return false;
	}

	void* pShellcode = nullptr;
	if (!ShellcodeHelper::AllocateAndWriteShellcodeAndExecute(dummyCtx, hProcess, pMappingDataAlloc, pShellcode))
	{
		return false;
	}

	Cleanup::WaitAndCleanUp(dummyCtx, hProcess, pTargetBase, pNtHeaders, pShellcode, pMappingDataAlloc, true, true, true, true);

	return true;
}

static int MercuryInjectPid(DWORD pid, const std::wstring& DLL_PATH)
{
	if (pid == 0)
	{
		std::cout << "Mercury: no target PID\n";
		return 0;
	}

	HANDLE hProcess = OpenProcess(PROCESS_ALL_ACCESS, FALSE, pid);
	if (!hProcess)
	{
		std::cout << "Mercury: OpenProcess failed for PID " << pid
		          << " (err " << GetLastError() << ")\n";
		return 0;
	}

	std::vector<BYTE> dllData = LoadFileToBuffer(DLL_PATH);
	if (dllData.empty())
	{
		std::wcout << L"Mercury: could not read DLL: " << DLL_PATH << L"\n";
		CloseHandle(hProcess);
		return 0;
	}

	ManualMapHeadless(hProcess, dllData);

	CloseHandle(hProcess);
	std::cout << "Mercury: loaded into PID " << pid << "\n";
	return 0;
}

int Mercury::Run(const std::wstring& TARGET_PROCESS, const std::wstring& DLL_PATH)
{
	DWORD pid = GetProcessIdByName(TARGET_PROCESS);
	if (pid == 0)
	{
		std::wcout << L"Mercury: process not found: " << TARGET_PROCESS << L"\n";
		return 0;
	}
	return MercuryInjectPid(pid, DLL_PATH);
}

int Mercury::Run(unsigned long pid, const std::wstring& DLL_PATH)
{
	return MercuryInjectPid(static_cast<DWORD>(pid), DLL_PATH);
}

#include "ShellCode/StartRoutine.h"
#include "ManualMap/ManualMap.h"
#include "Mercury/MercuryApi.h"

#include <TlHelp32.h>
#include <iostream>
#define DLL_PATH_X86 TEXT("ProcessHooker.dll")
#define DLL_PATH_X64 TEXT("C:\\Users\\justi\\C++ Code\\Internal Base Starter\\ProcessHooker\\ProcessHooker\\out\\build\\x64-Release\\ProcessHooker.dll")
#define PROCESS_NAME_X64 TEXT("java.exe")
#define PROCESS_NAME_X86 TEXT("notepad++.exe")

#define LOAD_LIBRARY_NAME_A "LoadLibraryA"
#define LOAD_LIBRARY_NAME_W	"LoadLibraryW"

#ifdef UNICODE
#define LOAD_LIBRARY_NAME LOAD_LIBRARY_NAME_W
#else
#define LOAD_LIBRARY_NAME LOAD_LIBRARY_NAME_A
#endif

#ifdef _WIN64
#define DLL_PATH		DLL_PATH_X64
#define PROCESS_NAME	PROCESS_NAME_X64
#else
#define DLL_PATH		DLL_PATH_X86
#define PROCESS_NAME	PROCESS_NAME_X86
#endif


static std::wstring TCharToWide(const TCHAR* s)
{
#ifdef UNICODE
	return std::wstring(s ? s : L"");
#else
	if (!s || !*s) return L"";
	int n = MultiByteToWideChar(CP_ACP, 0, s, -1, nullptr, 0);   // includes null terminator
	std::wstring w(n > 0 ? n - 1 : 0, L'\0');
	if (n > 1) MultiByteToWideChar(CP_ACP, 0, s, -1, w.data(), n);
	return w;
#endif
}

// argv is ANSI (we use plain main), so convert explicitly regardless of UNICODE.
static std::wstring AnsiToWide(const char* s)
{
	if (!s || !*s) return L"";
	int n = MultiByteToWideChar(CP_ACP, 0, s, -1, nullptr, 0);
	std::wstring w(n > 0 ? n - 1 : 0, L'\0');
	if (n > 1) MultiByteToWideChar(CP_ACP, 0, s, -1, w.data(), n);
	return w;
}

// "12345" -> true + pid; any non-digit -> false (treat arg as a process name).
static bool ParsePid(const char* s, DWORD& outPid)
{
	if (!s || !*s) return false;
	unsigned long long pid = 0;
	for (const char* p = s; *p; ++p)
	{
		if (*p < '0' || *p > '9') return false;
		pid = pid * 10ull + static_cast<unsigned long long>(*p - '0');
		if (pid > 0xFFFFFFFFull) return false;
	}
	outPid = static_cast<DWORD>(pid);
	return true;
}

bool IsCorrectTargetArchitecture(HANDLE hProc)
{
	BOOL bTarget = FALSE;
	if (!IsWow64Process(hProc, &bTarget))
	{
		printf("Can't confirm target process architecture: 0x%X\n", GetLastError());
		return false;
	}

	BOOL bHost = FALSE;
	IsWow64Process(GetCurrentProcess(), &bHost);

	return (bTarget == bHost);
}

int MercuryEntry(const TCHAR* szProc, const TCHAR* dllPath)
{
	std::wstring proc = TCharToWide(szProc);
	std::wstring dll  = TCharToWide(dllPath);
	return Mercury::Run(proc, dll);
}

int ManualMapEntry(const TCHAR* szProc)
{
	// print proc
	_tprintf(_T("%s\n"), szProc);

	PROCESSENTRY32 PE32{ 0 };
	PE32.dwSize = sizeof(PE32);

	HANDLE hSnap = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);
	if (hSnap == INVALID_HANDLE_VALUE)
	{
		DWORD Err = GetLastError();
		printf("CreateToolhelp32Snapshot failed: 0x%X\n", Err);
		system("PAUSE");
		return 0;
	}

	DWORD PID = 0;
	BOOL bRet = Process32First(hSnap, &PE32);
	while (bRet)
	{
		if (_tcsicmp(PE32.szExeFile, szProc) == 0)   
		{
			PID = PE32.th32ProcessID;
			break;
		}
		bRet = Process32Next(hSnap, &PE32);
	}

	CloseHandle(hSnap);

	HANDLE hProc = OpenProcess(PROCESS_ALL_ACCESS, FALSE, PID);
	if (!hProc)
	{
		DWORD Err = GetLastError();
		printf("OpenProcess failed: 0x%X\n", Err);
		system("PAUSE");
		return 0;
	}

	if (!IsCorrectTargetArchitecture(hProc))
	{
		printf("Invalid target process (architecture mismatch).\n");
		CloseHandle(hProc);
		system("PAUSE");
		return 0;
	}

	if (!ManualMap(hProc, szDllFile))
	{
		CloseHandle(hProc);
		printf("Something went wrong FeelsBadMan\n");
		system("PAUSE");
		return 0;
	}

	CloseHandle(hProc);

	return 0;
}

HANDLE GetProcessByName(const TCHAR* szProcName, DWORD dwDesiredAccess = PROCESS_ALL_ACCESS)
{
	HANDLE hSnap = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);
	if (hSnap == INVALID_HANDLE_VALUE)
	{
		return nullptr;
	}

	PROCESSENTRY32 PE32{ 0 };
	PE32.dwSize = sizeof(PE32);

	BOOL bRet = Process32First(hSnap, &PE32);
	while (bRet)
	{
		if (!_tcsicmp(PE32.szExeFile, szProcName))
		{
			break;
		}

		bRet = Process32Next(hSnap, &PE32);
	}

	CloseHandle(hSnap);

	if (!bRet)
	{
		return nullptr;
	}

	return OpenProcess(dwDesiredAccess, FALSE, PE32.th32ProcessID);
}

bool InjectDll(const TCHAR* szProcess, const TCHAR* szPath, LAUNCH_METHOD Method)
{

	// custom loaders
	if (Method == LM_ManualMap)
	{
		// manual map special
		return ManualMapEntry( PROCESS_NAME );
	}


	if (Method == LM_Mercury)
	{
		return MercuryEntry( PROCESS_NAME, DLL_PATH );
	}
	

	HANDLE hProc = GetProcessByName(szProcess);
	if (!hProc)
	{
		DWORD dwErr = GetLastError();
		printf("OpenProcess failed: 0x%08X\n", dwErr);

		return false;
	}

	if (!IsCorrectTargetArchitecture(hProc))
	{
		printf("Invalid target process (architecture mismatch).\n");
		CloseHandle(hProc);
		return false;
	}

	auto len = _tcslen(szPath) * sizeof(TCHAR);
	void * pArg = VirtualAllocEx(hProc, nullptr, len, MEM_COMMIT | MEM_RESERVE, PAGE_EXECUTE_READWRITE);
	if (!pArg)
	{
		DWORD dwErr = GetLastError();
		printf("VirtualAllocEx failed: 0x%08X\n", dwErr);

		CloseHandle(hProc);

		return false;
	}

	BOOL bRet = WriteProcessMemory(hProc, pArg, szPath, len, nullptr);
	if (!bRet)
	{
		DWORD dwErr = GetLastError();
		printf("WriteProcessMemory failed: 0x%08X\n", dwErr);

		VirtualFreeEx(hProc, pArg, 0, MEM_RELEASE);
		CloseHandle(hProc);

		return false;
	}

	f_Routine* p_LoadLibrary = reinterpret_cast<f_Routine*>(GetProcAddressEx(hProc, TEXT("kernel32.dll"), LOAD_LIBRARY_NAME));
	if (!p_LoadLibrary)
	{		
		printf("Can't find LoadLibrary\n");

		VirtualFreeEx(hProc, pArg, 0, MEM_RELEASE);
		CloseHandle(hProc);

		return false;
	}

	UINT_PTR hDllOut = 0;
	DWORD last_error = 0;
	DWORD dwErr = StartRoutine(hProc, p_LoadLibrary, pArg, Method, last_error, hDllOut);

	if (Method != LM_QueueUserAPC)
	{
		VirtualFreeEx(hProc, pArg, 0, MEM_RELEASE);
	}

	CloseHandle(hProc);

	if (dwErr)
	{
		printf("StartRoutine failed: 0x%08X\n", dwErr);
		printf("	LastWin32Error: 0x%08X\n", last_error);

		return false;
	}

	printf("Success! LoadLibrary returned 0x%p\n", reinterpret_cast<void*>(hDllOut));

	return true;
}

int main(int argc, char** argv)
{
	// Usage:
	//   Loader.exe                      -> default inject into java.exe (first match)
	//   Loader.exe <pid>                -> Mercury manual-map into that exact PID
	//   Loader.exe <name.exe>           -> Mercury manual-map into first process of that name
	//   Loader.exe <pid|name> <dllPath> -> override the DLL path
	if (argc >= 2)
	{
		std::wstring dll = (argc >= 3) ? AnsiToWide(argv[2]) : TCharToWide(DLL_PATH);

		DWORD pid = 0;
		if (ParsePid(argv[1], pid))
		{
			printf("Mercury: injecting into PID %lu\n", pid);
			Mercury::Run(static_cast<unsigned long>(pid), dll);
		}
		else
		{
			std::wstring name = AnsiToWide(argv[1]);
			wprintf(L"Mercury: injecting into \"%s\"\n", name.c_str());
			Mercury::Run(name, dll);
		}

		printf("Press enter to exit.\n");
		std::cin.get();
		return 0;
	}

	InjectDll(PROCESS_NAME_X64, DLL_PATH, LM_Mercury);
	//InjectDll(PROCESS_NAME_X64, DLL_PATH, LM_ManualMap);
	//InjectDll(PROCESS_NAME_X64, DLL_PATH, LM_HijackThread);
	//InjectDll(PROCESS_NAME_X64, DLL_PATH, LM_NtCreateThreadEx);
	//InjectDll(PROCESS_NAME_X64, DLL_PATH, LM_QueueUserAPC);
	//InjectDll(PROCESS_NAME_X64, DLL_PATH, LM_SetWindowsHookEx);

	printf("Press enter to exit.\n");
	std::cin.get();

	return 0;
}
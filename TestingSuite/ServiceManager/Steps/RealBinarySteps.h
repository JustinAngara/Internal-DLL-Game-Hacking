#pragma once
#include <Windows.h>
#include <string>

// Reusable steps that drive the ACTUAL compiled artifacts next to TestSuite.exe
// (AntiCheatTester.exe, ProcessHooker.dll, Loader.exe) -- no in-process
// abstractions. Test cases compose these to run real-binary e2e scenarios.
namespace Steps { namespace Bin
{
	// Absolute path to a file sitting next to the running test executable.
	std::wstring PathNextToSelf(const wchar_t* fileName);

	// Validate a PE on disk is a valid x64 image; needDll selects DLL vs EXE.
	bool ValidImage(const std::wstring& path, bool needDll);

	// A launched AntiCheatTester.exe with its console captured and stdin fed.
	struct AcProc
	{
		PROCESS_INFORMATION pi{};
		HANDLE stdoutFile = nullptr;
		HANDLE stdinWrite = nullptr;
		std::wstring outFile;
		bool ok = false;
	};

	// Launch the real AntiCheatTester.exe with stdout captured to a temp file and
	// a pipe on stdin (so its std::cin.get() loop does not deadlock).
	AcProc LaunchAntiCheat();

	// Push newlines into the anti-cheat's stdin so its game loop keeps moving.
	void Feed(AcProc& p);

	// Whatever the anti-cheat has printed so far.
	std::string ReadOutput(const AcProc& p);

	// Is the launched anti-cheat still running?
	bool Alive(const AcProc& p);

	// How many processes have this image name (the AC spawns a child copy).
	int CountByName(const wchar_t* imageName);

	// Terminate the anti-cheat, close handles, and kill its lingering child copy.
	void Teardown(AcProc& p);
}}

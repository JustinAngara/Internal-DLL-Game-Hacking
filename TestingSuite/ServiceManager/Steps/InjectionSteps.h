#pragma once
#include <Windows.h>
#include <string>

// Reusable injection steps (the cheat "getting in"). Used by ProcessHooker
// tests and any journey that needs the DLL loaded into a target.
namespace Steps { namespace Injection
{
	// Absolute path to ProcessHooker.dll sitting next to the test executable.
	std::wstring DllPathNextToSelf();

	// Classic LoadLibrary injection: write the path, CreateRemoteThread on
	// LoadLibraryW. Returns true once the remote load has been driven.
	bool Inject(HANDLE hProc, const std::wstring& dllPath);
}}

#pragma once
#include "../ServiceManager.h"

// Thin abstraction over the Loader. Its export resolver (GetProcAddressEx)
// walks a target process's module exports via ReadProcessMemory; the tests
// below point it at this process so they need no external target.
//
// GetProcAddressEx is in LoaderLib, which the TestSuite links, so these are
// real linkable checks (unlike the manual-map path, which injects a DLL and
// is deliberately left out of the suite).
namespace LDHandler
{
	// export resolver against this process
	bool ResolvesKnownExport();      // kernel32!GetProcAddress resolves
	bool ResolvedAddressMatchesWinApi();
	bool BogusExportReturnsNull();
	bool BogusModuleReturnsNull();

	// e2e: resolve an export inside another live process via the loader's walk
	bool ResolvesExportInRemoteProcess();
}

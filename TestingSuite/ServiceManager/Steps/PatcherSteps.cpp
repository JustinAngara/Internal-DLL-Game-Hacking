#include "PatcherSteps.h"

// Forward-declared on purpose: MemoryPatcher.h defines a non-inline global array,
// so including it from another translation unit breaks the link.
namespace MemoryPatcher { PVOID ScanPatch(LPCSTR funcName); void PatchAll(); }

void* Steps::Patcher::Scan(const char* ntdllExport) { return MemoryPatcher::ScanPatch(ntdllExport); }
void  Steps::Patcher::SweepAll()                    { MemoryPatcher::PatchAll(); }

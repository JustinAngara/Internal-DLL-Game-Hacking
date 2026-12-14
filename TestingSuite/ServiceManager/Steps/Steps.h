#pragma once
// Reusable cross-service step library. Service handlers compose these small,
// well-named primitives into scenarios instead of duplicating orchestration.
// Each step wraps a real product call from the correct library:
//   Process/Injection/Hook  -> AntiCheat + Win32
//   Loader                  -> LoaderLib (StartRoutine, GetProcAddressEx)
//   Obfuscation             -> CheatBaseObf (SpoofRet, Test)
//   Mem/Pattern/Str/Vec     -> CheatBaseSdk (ProcessHooker SDK)
//   Timing/Thread/Feature/Log/Patcher -> AntiCheatLib (AntiDbg, Detections, Logger, MemoryPatcher)

// orchestration
#include "ProcessSteps.h"
#include "InjectionSteps.h"
#include "LoaderSteps.h"
#include "RealBinarySteps.h"
#include "HookSteps.h"
#include "ObfuscationSteps.h"

// ProcessHooker SDK
#include "MemorySteps.h"
#include "PatternSteps.h"
#include "StringSteps.h"
#include "MathSteps.h"

// AntiCheat modules
#include "TimingSteps.h"
#include "ThreadSteps.h"
#include "FeatureSteps.h"
#include "LoggerSteps.h"
#include "PatcherSteps.h"

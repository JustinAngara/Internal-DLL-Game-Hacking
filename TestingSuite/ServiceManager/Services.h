#pragma once
// One include that pulls in every service handler plus the service flags.
// Suite test headers include this and nothing else from ServiceManager.
#include "ServiceManager.h"
#include "Steps/Steps.h"           // reusable cross-service step library
#include "AntiCheat/AntiCheatHandler.h"
#include "ProcessHooker/ProcessHookerHandler.h"
#include "Loader/LoaderHandler.h"

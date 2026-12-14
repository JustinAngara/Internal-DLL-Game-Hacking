#pragma once
// One include that pulls in every service handler plus the service flags.
// Suite test headers include this and nothing else from ServiceManager.
#include "ServiceManager.h"
#include "AntiCheat/AntiCheatHandler.h"
#include "ProcessHooker/ProcessHookerHandler.h"
#include "Loader/LoaderHandler.h"
#include "Integration/IntegrationHandler.h"

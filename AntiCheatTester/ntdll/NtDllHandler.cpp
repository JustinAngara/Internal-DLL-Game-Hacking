#include "NtDllHandler.h"
#include <stdlib.h>



int* NT::GetProcList()
{
    int*  procList     = NULL;
    ULONG procListSize = 0;

    NtQuerySystemInformation(SystemProcessInformation, procList, procListSize, &procListSize);
    int* resized = (int*)realloc(procList, procListSize);
    if (!resized) { free(procList); return NULL; }   // on failure the original is freed, not leaked
    procList = resized;
    NtQuerySystemInformation(SystemProcessInformation, procList, procListSize, &procListSize);

    return procList;
}

int* NT::GetDriverList()
{
    int*  driverList     = NULL;
    ULONG driverListSize = 0;

    NtQuerySystemInformation(SystemModuleInformation, driverList, driverListSize, &driverListSize);
    int* resized = (int*)realloc(driverList, driverListSize);
    if (!resized) { free(driverList); return NULL; }   // on failure the original is freed, not leaked
    driverList = resized;
    NtQuerySystemInformation(SystemModuleInformation, driverList, driverListSize, &driverListSize);

    return driverList;
}
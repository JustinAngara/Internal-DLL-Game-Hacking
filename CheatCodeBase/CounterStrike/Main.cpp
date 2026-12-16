#include <Windows.h>
#include "Main.h"
#include <stdio.h>
#include <iostream>
#include "../src/Obfuscation/Registery/ObfuscateRegister.h"
#include "../src/Obfuscation/HideProcess/HideProcess.h"

#pragma comment(lib, "d3d11.lib")
#pragma comment(lib, "dxgi.lib")

DWORD WINAPI CS2::CounterStrikeThread(LPVOID lpParam)
{
    std::cout << "bang\n";
    HideProcess::Run();
    /*
    printf("now in the counter strike thread");
    HMODULE hModule = static_cast<HMODULE>(lpParam);

    AllocConsole();
    FILE* console;
    auto ref = freopen_s(&console, "CONOUT$", "w", stdout);

    std::cout << "hello!\n";

    ObfuscateRegister r;

    r.Populate();
    r.Run();


    while (true) 
    {
        if (GetAsyncKeyState(VK_END) & 0x8000) {
            break; 
        }

        Sleep(10); 
    }

    if (console) 
    {
        fclose(console);
    }
    FreeConsole();

    FreeLibraryAndExitThread(hModule, 0);
    */
    return 0; 
}


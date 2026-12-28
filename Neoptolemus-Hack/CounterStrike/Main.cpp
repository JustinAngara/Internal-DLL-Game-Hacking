#include <Windows.h>
#include "Main.h"
#include <stdio.h>
#include <iostream>
#include "../src/Obfuscation/Registery/ObfuscateRegister.h"
#include "../src/Obfuscation/HideProcess/HideProcess.h"
#include "../src/MiscFeatures/OBSHider/HideOBS.h"
#pragma comment(lib, "d3d11.lib")
#pragma comment(lib, "dxgi.lib")

DWORD WINAPI CS2::CounterStrikeThread(LPVOID lpParam)
{
    AllocConsole();
    FILE* console; (void)freopen_s(&console, "CONOUT$", "w", stdout);
    std::cout << "bang\n" << std::flush;   // a console window pops up with the output
    //HideProcess::Run();
    std::cout << "now testing\n";
    OBSHider::Run();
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


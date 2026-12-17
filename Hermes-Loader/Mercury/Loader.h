#pragma once
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <wrl.h>
#include <string>

namespace Loader
{
    LRESULT CALLBACK WndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam);
    int WINAPI Run(HINSTANCE hInstance, HINSTANCE hPrevInstance, PWSTR cmdLine, int nCmdShow);

    void OnJsMessage(const std::wstring& msg);

    std::wstring PathToFileUri(const std::wstring& path);
    std::wstring ExeDir();

}

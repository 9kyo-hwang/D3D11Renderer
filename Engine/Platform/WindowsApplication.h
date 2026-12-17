#pragma once

#include "WindowsWindow.h"

#include <Windows.h>
#include <memory>

class WindowsApplication
{
public:
    WindowsApplication(const HINSTANCE hInstance = GetModuleHandle(nullptr));
    ~WindowsApplication();

    void PumpMessages();

    WindowsWindow& MakeWindow();
    void InitializeWindow(const WindowDefinition& definition);

private:
    static bool RegisterClass(const HINSTANCE hInstance);
    static LRESULT CALLBACK AppWndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam);

private:
    HINSTANCE _instanceHandle = nullptr;

    WindowsWindow _window;
    // std::IWindowsMessageHandler* MessageHandler;
};


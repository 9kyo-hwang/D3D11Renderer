#pragma once

#include <Windows.h>
#include <cstdint>
#include <string>

class WindowsApplication;

struct WindowDefinition
{
    int32_t width = 0;
    int32_t height = 0;
    std::wstring title = L"CraftWindow";
};

class WindowsWindow
{
public:
    WindowsWindow();
    ~WindowsWindow();

    static const wchar_t AppWindowClass[];

public:
    void Initialize(WindowsApplication* const application, const WindowDefinition& definition, const HINSTANCE hInstance);
    void Show();

private:
    WindowsApplication* _owningApplication = nullptr;
    HWND _hwnd = nullptr;
    WindowDefinition _definition;
};


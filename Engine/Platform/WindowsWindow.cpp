#include "WindowsWindow.h"

const wchar_t WindowsWindow::AppWindowClass[] = L"CraftWindowClass";

WindowsWindow::WindowsWindow()
{
    
}

WindowsWindow::~WindowsWindow()
{

}

void WindowsWindow::Initialize(WindowsApplication* const application, const WindowDefinition& definition, const HINSTANCE hInstance)
{
    _owningApplication = application;
    _definition = definition;

    uint32_t windowExStyle = 0;
    uint32_t windowStyle = WS_OVERLAPPEDWINDOW;

    int32_t clientWidth = definition.width;
    int32_t clientHeight = definition.height;

    // (0, 0) 기준 [0, 0] 크기 보더
    RECT borderRect{ 0, 0, clientWidth, clientHeight };
    AdjustWindowRect(&borderRect, windowStyle, false);

    int32_t windowWidth = borderRect.right - borderRect.left;
    int32_t windowHeight = borderRect.bottom - borderRect.top;

    int32_t windowX = (GetSystemMetrics(SM_CXSCREEN) - windowWidth) / 2;
    int32_t windowY = (GetSystemMetrics(SM_CYSCREEN) - windowHeight) / 2;

    _hwnd = CreateWindowExW(
        windowExStyle,
        AppWindowClass,
        _definition.title.c_str(),
        windowStyle,
        windowX, windowY,
        windowWidth, windowHeight,
        nullptr,
        nullptr,
        hInstance,
        nullptr
    );

    if (nullptr == _hwnd)
    {
        const uint32_t error = GetLastError();
        throw std::exception("Window Creation Failed");
        return;
    }
}

void WindowsWindow::Show()
{
    ::ShowWindow(_hwnd, SW_SHOW);
}

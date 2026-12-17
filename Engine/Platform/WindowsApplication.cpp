#include "WindowsApplication.h"
#include "WindowsWindow.h"

#include <cstring>
#include <exception>

WindowsApplication::WindowsApplication(const HINSTANCE hInstance)
    : _instanceHandle(hInstance)
{
    bool classRegistered = RegisterClass(_instanceHandle);
}

WindowsApplication::~WindowsApplication()
{

}

void WindowsApplication::PumpMessages()
{
    MSG msg;
    while (PeekMessage(&msg, nullptr, 0, 0, PM_REMOVE))
    {
        TranslateMessage(&msg);
        DispatchMessage(&msg);
    }
}

WindowsWindow& WindowsApplication::MakeWindow()
{
    return _window;
}

void WindowsApplication::InitializeWindow(const WindowDefinition& definition)
{
    _window.Initialize(this, definition, _instanceHandle);
}

bool WindowsApplication::RegisterClass(const HINSTANCE hInstance)
{
    WNDCLASS wc;
    std::memset(&wc, 0, sizeof(wc));

    wc.lpfnWndProc = AppWndProc;
    wc.hInstance = hInstance;
    wc.lpszClassName = WindowsWindow::AppWindowClass;

    if (!::RegisterClassW(&wc))
    {
        MessageBox(NULL, L"Window Registration Failed!", L"Error!", MB_ICONEXCLAMATION | MB_OK);
        throw std::exception("Window Registration Failed!");
        return false;
    }

    return true;
}

LRESULT WindowsApplication::AppWndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam)
{
    switch (msg)
    {
    case WM_DESTROY:
        ::PostQuitMessage(0);
        return 0;
    }

    return ::DefWindowProcW(hwnd, msg, wParam, lParam);
}

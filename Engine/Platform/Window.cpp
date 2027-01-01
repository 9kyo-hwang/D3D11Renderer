#include "Window.h"

#include <stdexcept>
#include <cassert>

const wchar_t Window::AppWindowClass[] = L"CraftWindowClass";

Window::Window()
{
    
}

Window::~Window()
{
    assert(_hwnd == nullptr);
}

// UE에서는 Application에서 전역 WindowsApplication 포인터를 활용: 여러 Window랑 플랫폼 이벤트 관리 차원에서 편한 구조
// 여기서는 GWLP_USERDATA에 Application 포인터를 넘겨 App 1 : Window N 관리 구조(모든 HWND이 동일한 App 포인터)
void Window::Initialize(Application* const application, const WindowDefinition& definition, const HINSTANCE hInstance)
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
        application
    );

    if (nullptr == _hwnd)
    {
        const uint32_t error = GetLastError();
        throw std::exception("Window Creation Failed");
        return;
    }
}

void Window::Destroy() noexcept
{
    if (!_hwnd)
    {
        return;
    }

    if (!::DestroyWindow(_hwnd))
    {
        const DWORD error = ::GetLastError();
        std::fprintf(stderr, "DestroyWindow failed (%lu)\n", error);
        std::terminate();
    }

    _hwnd = nullptr;
}

void Window::Show()
{
    ::ShowWindow(_hwnd, SW_SHOW);
}

void Window::Hide()
{
    ::ShowWindow(_hwnd, SW_HIDE);
}

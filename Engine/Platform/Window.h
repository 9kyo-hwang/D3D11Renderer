#pragma once

#include <Windows.h>
#include <cstdint>
#include <string>
#include "WindowDefinition.h"

class Application;

class Window
{
public:
    Window();
    ~Window();

    static const wchar_t AppWindowClass[];

public:
    HWND GetHWnd() const { return _hwnd; }
    const WindowDefinition& GetDefinition() const { return _definition; }

    void Initialize(Application* const application, const WindowDefinition& definition, const HINSTANCE hInstance);
    void Destroy() noexcept;
    void Show();
    void Hide();

private:
    Application* _owningApplication = nullptr;
    HWND _hwnd = nullptr;
    WindowDefinition _definition;
};


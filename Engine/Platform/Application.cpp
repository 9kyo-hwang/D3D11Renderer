#include "Application.h"

#include <cstring>
#include <exception>

Application::Application(const HINSTANCE hInstance)
    : _instanceHandle(hInstance)
{
    bool classRegistered = RegisterClass(_instanceHandle);
}

Application::~Application()
{

}

bool Application::PumpMessages()
{
    MSG msg;
    while (PeekMessage(&msg, nullptr, 0, 0, PM_REMOVE))
    {
        if (msg.message == WM_QUIT)
        {
            return false;
        }

        TranslateMessage(&msg);
        DispatchMessage(&msg);
    }

    return true;
}

void Application::InitializeWindow(const WindowDefinition& definition)
{
    _window.Initialize(this, definition, _instanceHandle);
}

void Application::DestroyWindow() noexcept
{
    _window.Destroy();
}

LRESULT Application::AppWndProc(HWND hwnd, uint32_t msg, WPARAM wParam, LPARAM lParam)
{
    // WM_CREATE보다 먼저 전달되는 메시지
    if (msg == WM_NCCREATE)
    {
        // Window 생성할 때 Application 포인터를 넘겼으므로, 복원 가능
        const CREATESTRUCTW* createStruct = reinterpret_cast<const CREATESTRUCTW*>(lParam);
        Application* application = static_cast<Application*>(createStruct->lpCreateParams);
        ::SetWindowLongPtrW(hwnd, GWLP_USERDATA, reinterpret_cast<LONG_PTR>(application));
    }

    Application* application = reinterpret_cast<Application*>(GetWindowLongPtr(hwnd, GWLP_USERDATA));
    if (application)
    {
        const LRESULT result = application->ProcessMessage(hwnd, msg, wParam, lParam);
        if (msg == WM_NCDESTROY)
        {
            ::SetWindowLongPtrW(hwnd, GWLP_USERDATA, 0);
        }

        return result;
    }

    return ::DefWindowProcW(hwnd, msg, wParam, lParam);
}

// Static AppWndProc -> Instance ProcessMessage
LRESULT Application::ProcessMessage(HWND hwnd, uint32_t msg, WPARAM wParam, LPARAM lParam)
{
    switch (msg)
    {
        // Key down
    case WM_SYSKEYDOWN:
    case WM_KEYDOWN:
    {
        // Character code is stored in WPARAM
        const int32_t win32Key = static_cast<int32_t>(wParam);

        // The actual key to use.  Some keys will be translated into other keys. 
        // I.E VK_CONTROL will be translated to either VK_LCONTROL or VK_RCONTROL as these
        // keys are never sent on their own
        int32_t actualKey = win32Key;

        // LPARAM bit 30 will be ZERO for new presses, or ONE if this is a repeat
        bool isRepeat = (lParam & 0x40000000) != 0;

        //switch (win32Key)
        //{
        //case VK_MENU:
        //    // Differentiate between left and right alt
        //    if ((lParam & 0x1000000) == 0)
        //    {
        //        actualKey = VK_LMENU;
        //        isRepeat = ModifierKeyState[EModifierKey::LeftAlt];
        //        ModifierKeyState[EModifierKey::LeftAlt] = true;
        //    }
        //    else
        //    {
        //        actualKey = VK_RMENU;
        //        isRepeat = ModifierKeyState[EModifierKey::RightAlt];
        //        ModifierKeyState[EModifierKey::RightAlt] = true;
        //    }
        //    break;
        //case VK_CONTROL:
        //    // Differentiate between left and right control
        //    if ((lParam & 0x1000000) == 0)
        //    {
        //        actualKey = VK_LCONTROL;
        //        isRepeat = ModifierKeyState[EModifierKey::LeftControl];
        //        ModifierKeyState[EModifierKey::LeftControl] = true;
        //    }
        //    else
        //    {
        //        actualKey = VK_RCONTROL;
        //        isRepeat = ModifierKeyState[EModifierKey::RightControl];
        //        ModifierKeyState[EModifierKey::RightControl] = true;
        //    }
        //    break;
        //case VK_SHIFT:
        //    // Differentiate between left and right shift
        //    actualKey = MapVirtualKey((lParam & 0x00ff0000) >> 16, MAPVK_VSC_TO_VK_EX);
        //    if (actualKey == VK_LSHIFT)
        //    {
        //        isRepeat = ModifierKeyState[EModifierKey::LeftShift];
        //        ModifierKeyState[EModifierKey::LeftShift] = true;
        //    }
        //    else
        //    {
        //        isRepeat = ModifierKeyState[EModifierKey::RightShift];
        //        ModifierKeyState[EModifierKey::RightShift] = true;
        //    }
        //    break;
        //case VK_CAPITAL:
        //    ModifierKeyState[EModifierKey::CapsLock] = (::GetKeyState(VK_CAPITAL) & 0x0001) != 0;
        //    break;
        //default:
        //    // No translation needed
        //    break;
        //}

        // Get the character code from the virtual key pressed.  If 0, no translation from virtual key to character exists
        uint32_t charCode = ::MapVirtualKey(win32Key, MAPVK_VK_TO_CHAR);
        const bool result = _messageHandler && _messageHandler->OnKeyDown(actualKey, charCode, isRepeat);

        // Always return 0 to handle the message or else windows will beep
        if (result || msg != WM_SYSKEYDOWN)
        {
            // Handled
            return 0;
        }
    }
    break;

    case WM_SYSKEYUP:
    case WM_KEYUP:
    {
        // Character code is stored in WPARAM
        int32_t win32Key = static_cast<int32_t>(wParam);

        // The actual key to use.  Some keys will be translated into other keys. 
        // I.E VK_CONTROL will be translated to either VK_LCONTROL or VK_RCONTROL as these
        // keys are never sent on their own
        int32_t actualKey = win32Key;

        //bool modifierKeyReleased = false;
        //switch (win32Key)
        //{
        //case VK_MENU:
        //    // Differentiate between left and right alt
        //    if ((lParam & 0x1000000) == 0)
        //    {
        //        actualKey = VK_LMENU;
        //        ModifierKeyState[EModifierKey::LeftAlt] = false;
        //    }
        //    else
        //    {
        //        actualKey = VK_RMENU;
        //        ModifierKeyState[EModifierKey::RightAlt] = false;
        //    }
        //    break;
        //case VK_CONTROL:
        //    // Differentiate between left and right control
        //    if ((lParam & 0x1000000) == 0)
        //    {
        //        actualKey = VK_LCONTROL;
        //        ModifierKeyState[EModifierKey::LeftControl] = false;
        //    }
        //    else
        //    {
        //        actualKey = VK_RCONTROL;
        //        ModifierKeyState[EModifierKey::RightControl] = false;
        //    }
        //    break;
        //case VK_SHIFT:
        //    // Differentiate between left and right shift
        //    actualKey = MapVirtualKey((lParam & 0x00ff0000) >> 16, MAPVK_VSC_TO_VK_EX);
        //    if (actualKey == VK_LSHIFT)
        //    {
        //        ModifierKeyState[EModifierKey::LeftShift] = false;
        //    }
        //    else
        //    {
        //        ModifierKeyState[EModifierKey::RightShift] = false;
        //    }
        //    break;
        //case VK_CAPITAL:
        //    ModifierKeyState[EModifierKey::CapsLock] = (::GetKeyState(VK_CAPITAL) & 0x0001) != 0;
        //    break;
        //default:
        //    // No translation needed
        //    break;
        //}

        // Get the character code from the virtual key pressed.  If 0, no translation from virtual key to character exists
        uint32_t charCode = ::MapVirtualKey(win32Key, MAPVK_VK_TO_CHAR);

        // Key up events are never repeats
        const bool isRepeat = false;
        const bool result = _messageHandler && _messageHandler->OnKeyUp(actualKey, charCode, isRepeat);

        // Note that we allow system keys to pass through to DefWndProc here, so that core features
        // like Alt+F4 to close a window work.
        if (result || msg != WM_SYSKEYUP)
        {
            // Handled
            return 0;
        }
    }
    break;

    case WM_SIZE:
    {
        // Note WM_SIZE provides the client dimension which is not equal to the window dimension if there is a windows border 
        if (_messageHandler)
        {
            const bool result = _messageHandler->OnSizeChanged(LOWORD(lParam), HIWORD(lParam), wParam == SIZE_MINIMIZED);
        }

        return 0;
    }

    case WM_CLOSE:
    {
        if (_messageHandler)
        {
            _messageHandler->OnWindowClose();
            return 0;
        }

        break;
    }

    case WM_DESTROY:
    {
        // PostQuitMessage(0) X
        return 0;
    }
    }

    return ::DefWindowProcW(hwnd, msg, wParam, lParam);
}

bool Application::RegisterClass(const HINSTANCE hInstance)
{
    WNDCLASS wc;
    std::memset(&wc, 0, sizeof(wc));

    wc.lpfnWndProc = AppWndProc;
    wc.hInstance = hInstance;
    wc.lpszClassName = Window::AppWindowClass;

    if (!::RegisterClassW(&wc))
    {
        MessageBox(NULL, L"Window Registration Failed!", L"Error!", MB_ICONEXCLAMATION | MB_OK);
        throw std::exception("Window Registration Failed!");
        return false;
    }

    return true;
}

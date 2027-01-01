#pragma once

#include "Window.h"
#include "ApplicationMessageHandler.h"

#include <Windows.h>
#include <memory>
#include <cstdint>

/*
* WindowsMessageHandler: Win32 메시지 처리. [외부 시스템의 OS 메시지 처리](ProcessMessage) 
* -> 추후 ImGui 같은 거 넣게 되면 Win32 메시지 그 자체를 넘길 필요가 있음. 이 때 추가
* ApplicationMessageHandler: 앱 이벤트 처리(키 코드, 버튼, 창 상태 등), [상위 계층에 이벤트 전달](OnKeyDown 등)
* -> UE에서는 Slate가 메시지를 처리하지만, 여기서는 UI 및 입력 시스템이 없어 Engine에 구현하자.
*/

class Application
{
public:
    Application(const HINSTANCE hInstance = GetModuleHandle(nullptr));
    ~Application();

    void SetMessageHandler(IApplicationMessageHandler& messageHandler) { _messageHandler = &messageHandler; }
    bool PumpMessages();
    void InitializeWindow(const WindowDefinition& definition);
    void DestroyWindow() noexcept;

    Window& GetWindow() { return _window; }

protected:
    static LRESULT CALLBACK AppWndProc(HWND hwnd, uint32_t msg, WPARAM wParam, LPARAM lParam);
    LRESULT ProcessMessage(HWND hwnd, uint32_t msg, WPARAM wParam, LPARAM lParam);

private:
    static bool RegisterClass(const HINSTANCE hInstance);

private:
    HINSTANCE _instanceHandle = nullptr;
    Window _window;
    IApplicationMessageHandler* _messageHandler = nullptr;
};


#include "EngineLoop.h"
#include "PlatformTime.h"
#include "App.h"

#include <Graphics/Renderer.h>
#include <iostream>

EngineLoop::EngineLoop() = default;
EngineLoop::~EngineLoop() = default;

void EngineLoop::Init(const EngineSettings& settings)
{
    PlatformTime::InitTiming();

    // 목표하는 최대 프레임을 통해 한 프레임에 걸리는 시간 기록
    _minFrameTime = settings.maxFrameRate > 0 ? 1.0 / settings.maxFrameRate : 0.0;

    _application.SetMessageHandler(*this);
    _application.InitializeWindow(settings.windowDefinition);

    _renderer = std::make_unique<Renderer>(_application.GetWindow().GetHWnd(), settings.vsync);

    _application.GetWindow().Show();

    // Engine 초기화
    _engine.Init();

    const double currentTime = PlatformTime::Seconds();

    App::SetCurrentTime(currentTime);
    App::UpdateLastTime();
    App::SetDeltaTime(0.0);
}

void EngineLoop::Tick()
{
    UpdateTimeAndHandleMaxTickRate();

    // WM_QUIT 케이스
    if (!_application.PumpMessages())
    {
        RequestExit();
        return;
    }

    // WM_CLOSE 등등 케이스
    if (IsExitRequested())
    {
        return;
    }

    _engine.Tick(App::GetDeltaTime());

    if (_minimized)
    {
        return;
    }

    if (_pendingWidth && _pendingHeight)
    {
        const uint32_t width = _pendingWidth;
        const uint32_t height = _pendingHeight;

        _pendingWidth = _pendingHeight = 0;

        _renderer->Resize(width, height);
    }

    _renderer->Draw();
}

void EngineLoop::Exit() noexcept
{
    _engine.Shutdown();

    _renderer.reset();

    _application.DestroyWindow();

    std::cout << "Engine Exit\n";
}

bool EngineLoop::OnKeyDown(const int32_t keyCode, const uint32_t characterCode, const bool isRepeat)
{
    // 지금은 다이렉트로 ESC 키 처리. 추후 Input 객체 추가되면 게임이나 UI가 입력을 먼저 쓰도록 수정
    if (keyCode == VK_ESCAPE)
    {
        RequestExit();
        return true;
    }

    return false;
}

void EngineLoop::OnWindowClose()
{
    RequestExit();
}

bool EngineLoop::OnSizeChanged(const int32_t width, const int32_t height, bool wasMinimized)
{
    // 창 생성 중에도 호출될 수 있다. 여기서는 요청만 기록한다.
    _minimized = wasMinimized || width <= 0 || height <= 0;

    _pendingWidth = _minimized ? 0u : static_cast<uint32_t>(width);
    _pendingHeight = _minimized ? 0u : static_cast<uint32_t>(height);
    
    return true;
}

void EngineLoop::UpdateTimeAndHandleMaxTickRate()
{
    // 현재 시간을 이전 시간에 저장
    App::UpdateLastTime();

    const double lastTime = App::GetLastTime();
    double currentTime = PlatformTime::Seconds();

    const double elapsedTime = currentTime - lastTime;
    const double waitTime = _minFrameTime - elapsedTime;

    // 타겟 프레임레이트가 60fps이면, 한 프레임 당 16.667ms가 걸려야 함
    // 만약 Update와 Render에 오래 걸렸다면(16.667ms 이상) 즉시 DeltaTime 세팅
    // 금방 끝났다면 남은 시간만큼 기다려야 함

    if (waitTime > 0.0)
    {
        const double targetTime = lastTime + _minFrameTime;

        // 시간이 많이 남았다면(2ms) 스레드 Wait
        // Sleep(0): 남은 시간 동안 다른 Runnable 스레드에게 실행 기회 양보
        if (waitTime > 0.002)
        {
            ::Sleep(static_cast<DWORD>((waitTime - 0.002) * 1000.0));
        }

        while (PlatformTime::Seconds() < targetTime)
        {
            ::Sleep(0);
        }

        currentTime = PlatformTime::Seconds();
    }

    App::SetCurrentTime(currentTime);
    App::SetDeltaTime(currentTime - lastTime);
}

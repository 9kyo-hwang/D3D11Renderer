#pragma once

#include <Platform/ApplicationMessageHandler.h>
#include <Platform/Application.h>

#include <Core/Noncopyable.h>
#include <Core/Core.h>
#include <Runtime/Engine.h>

#include "EngineSettings.h"

#include <memory>

class Renderer;

class ENGINE_API EngineLoop 
    : private Noncopyable   // private 상속 -> 외부에서 암시적 변환 차단
    , public IApplicationMessageHandler
{
public:
    EngineLoop();
    ~EngineLoop() override;

    void Init(const EngineSettings& settings);
    void Tick();
    void Exit() noexcept;

    bool IsExitRequested() const { return _exitRequested; }
    void RequestExit() { _exitRequested = true; }   // 각종 창 닫기 경로는 이쪽으로

private:
    //~Begin IApplicationMessageHandler
    bool OnKeyDown(const int32_t keyCode, const uint32_t characterCode, const bool isRepeat) override;
    void OnWindowClose() override;
    bool OnSizeChanged(const int32_t width, const int32_t height, bool wasMinimized) override;
    //~End IApplicationMessageHandler

    // UE에선 UEngine이 처리하나, 여기서는 별도 Engine 객체가 없어 Loop이 함께 처리
    void UpdateTimeAndHandleMaxTickRate();
    
private:
    // 엔진 시스템에서 프로그램 종료 요청
    bool _exitRequested = false;

    // Framerate(FPS): 초당 GPU가 몇 번 렌더링 할 것인가
    // TickRate: 초당 게임 상태를 몇 번 시뮬레이션 할 것인가

    // UE의 MaxFrameRate에 대응하는 개념.
    // 최대 프레임 수가 60 FPS -> 최소 프레임 간격 16.67ms
    double _minFrameTime = 0.0;
    
    Application _application;
    std::unique_ptr<Renderer> _renderer;    // HWND가 생성된 이후에 만들어야 해서 UniquePtr
    Engine _engine;

    bool _minimized = false;
    uint32_t _pendingWidth = 0;
    uint32_t _pendingHeight = 0;
};


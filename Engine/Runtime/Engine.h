#pragma once

#include <memory>
#include <cassert>

#include <Core/Noncopyable.h>

/**
* 현재 레벨 관리, 레벨 전환, 게임 실행
* UE에는 World(Level 여러 개 및 시간 관리)가 있지만 여기서는 Level로 통합
*/

class Level;

class Engine : private Noncopyable
{
public:
    Engine() = default;

    // UE에선 GEngine 변수로 전역 접근 경로 제공
    // EngineLoop이 Engine을 값 타입으로 유일 소유 -> 전역 접근을 위한 포인터만 정적으로 제공
    static Engine& Get()
    {
        assert(_instance != nullptr);
        return *_instance;
    }

public:
    void Init();
    void Tick(double deltaTime);
    void Shutdown();

    // 실행 중인 레벨이 교체되는 걸 방지하기 위해 "전환 요청" 기록
    // UE는 UGameplayStatics::OpenLevel(WorldContextObject, LevelName) 형태
    void OpenLevel(std::shared_ptr<Level> level);

    Level* GetCurrentLevel() const;

private:
    void ProcessLevelTransition();

private:
    inline static Engine* _instance = nullptr;

    std::shared_ptr<Level> _currentLevel;
    std::shared_ptr<Level> _pendingLevel;
};

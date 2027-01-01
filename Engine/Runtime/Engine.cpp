#include "Engine.h"

#include "Level.h"

Engine* Engine::_instance = nullptr;

Engine& Engine::Get()
{
    assert(_instance != nullptr);
    return *_instance;
}

void Engine::Init()
{
    assert(_instance == nullptr);
    _instance = this;
}

void Engine::Tick(double deltaTime)
{
    // Level 전환 요청이 있었다면
    if (_pendingLevel)
    {
        ProcessLevelTransition();
    }
    // 현재 레벨이 유효하면 추가/삭제 처리
    else if (_currentLevel)
    {
        _currentLevel->ProcessPendingActors();
    }

    if (!_currentLevel)
    {
        return;
    }

    _currentLevel->DispatchTick(deltaTime);
    _currentLevel->DispatchDraw();
}

void Engine::Shutdown() noexcept
{
    if (_currentLevel)
    {
        _currentLevel->DispatchEndPlay();
        _currentLevel.reset();
    }

    _pendingLevel.reset();

    _instance = nullptr;
}

void Engine::OpenLevel(std::shared_ptr<Level> level)
{
    if (!level || _currentLevel == level)
    {
        return;
    }

    if (level->_ended)
    {
        throw std::logic_error("Cannot open an ended Level");
    }

    _pendingLevel = std::move(level);
}

Level* Engine::GetCurrentLevel() const
{
    return _currentLevel.get();
}

void Engine::ProcessLevelTransition()
{
    // 바꿀 레벨이 없으면 X
    if (!_pendingLevel)
    {
        return;
    }

    // 현재 열려있는 레벨과 같은 거라면
    auto nextLevel = std::move(_pendingLevel);
    if (nextLevel == _currentLevel)
    {
        return;
    }

    if (nextLevel->_ended)
    {
        throw std::logic_error("Cannot open an ended Level");
    }

    // 현재 레벨이 있다면 정리 먼저
    if (_currentLevel)
    {
        _currentLevel->DispatchEndPlay();
        _currentLevel.reset();
    }

    _currentLevel = std::move(nextLevel);

    _currentLevel->DispatchInitialize();
    _currentLevel->ProcessPendingActors();
    _currentLevel->DispatchBeginPlay();
}

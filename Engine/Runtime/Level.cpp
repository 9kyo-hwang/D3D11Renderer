#include "Level.h"

void Level::DispatchInitialize()
{
    if (_begunPlay || _ended)
    {
        throw std::logic_error("Open a fresh Level instance");
    }

    Initialize();
}

void Level::DispatchBeginPlay()
{
    if (_begunPlay)
    {
        return;
    }

    _begunPlay = true;

    // BeginPlay는 하위 계층부터 Component -> Actor -> Level 순으로 호출되도록 설정
    // 상위 계층 게임 로직이 시작될 때 소유한 하위 계층이 모두 플레이 준비를 마친 상태로 만들기 위함
    for (auto& actor : _actors)
    {
        actor->DispatchBeginPlay();
    }

    BeginPlay();
}

void Level::DispatchTick(double deltaTime)
{
    if (!_begunPlay)
    {
        return;
    }

    Tick(deltaTime);

    for (auto& actor : _actors)
    {
        actor->DispatchTick(deltaTime);
    }
}

void Level::DispatchDraw()
{
    if (!_begunPlay)
    {
        return;
    }

    Draw();

    for (auto& actor : _actors)
    {
        actor->DispatchDraw();
    }
}

void Level::DispatchEndPlay()
{
    if (_ended)
    {
        return;
    }

    _ended = true;

    // EndPlay는 BeginPlay와 반대로 상위 계층부터 처리 시작
    if (_begunPlay)
    {
        _begunPlay = false;
        EndPlay();
    }

    // 플레이 중이던 Actor 종료
    for (auto& actor : _actors)
    {
        actor->DispatchEndPlay();
    }

    // 활성 Actor의 명시적 파괴 처리
    for (auto& actor : _actors)
    {
        if (actor->IsPendingDestroy())
        {
            actor->OnDestroyed();
        }

        // 외부에서 액터를 소유해도 종료된 Level에 접근하지 못하도록
        actor->_level.reset();
    }

    // 등록 대기 중인 Actor 정리
    for (auto& actor : _pendingActors)
    {
        if (actor->IsPendingDestroy())
        {
            actor->OnDestroyed();
        }

        actor->_level.reset();
    }

    _actors.clear();
    _pendingActors.clear();
}

void Level::ProcessPendingActors()
{
    // 이번에 처리할 생성 요청만 분리
    
    // BeginPlay나 OnDestroyed 시점에서 새 Actor가 생성된 케이스를 커버하기 위해
    // 호출 시점에 삭제 대상을 가져옴
    std::vector<std::shared_ptr<Actor>> pending;
    pending.swap(_pendingActors);

    // 파괴 요청된 Actor 분리
    std::vector<std::shared_ptr<Actor>> destroyed;

    for (const auto& actor : _actors)
    {
        if (actor->IsPendingDestroy())
        {
            destroyed.push_back(actor);
        }
    }

    std::erase_if(_actors, [](const auto& actor)
        {
            return actor->IsPendingDestroy();
        });

    // 파괴 이벤트 전달
    for (auto& actor : destroyed)
    {
        actor->DispatchEndPlay();
        actor->OnDestroyed();
        actor->_level.reset();
    }

    // 신규 Actor 등록
    for (auto& actor : pending)
    {
        // 신규 등록할 액터가 파괴 요청된 상태라면(같은 프레임에서 생성 - 삭제)
        // 파괴 수행 및 오너 레벨 초기화
        if (actor->IsPendingDestroy())
        {
            actor->OnDestroyed();
            actor->_level.reset();

            continue;
        }

        _actors.push_back(actor);
    }

    // 플레이 중 생성된 Actor 시작
    if (_begunPlay)
    {
        for (auto& actor : pending)
        {
            if (!actor->IsPendingDestroy())
            {
                actor->DispatchBeginPlay();
            }
        }
    }
}

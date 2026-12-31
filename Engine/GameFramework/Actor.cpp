#include "Actor.h"

/**
* UE에서 액터 파괴 처리
* Actor::Destroy()
*     ↓
* World::DestroyActor()
*     ↓
* Actor::Destroyed()
*     ├── RouteEndPlay()
*     ├── ReceiveDestroyed()
*     └── OnDestroyed.Broadcast()
*     ↓
* 월드 및 Level에서 제거
*     ↓
* MarkAsGarbage()
*     ↓
* 추후 GC에 의해 메모리 회수
*/

Actor::Actor()
{
    // TODO: SceneComponent Root로 등록
}

void Actor::Destroy()
{
    _pendingDestroy = true;
}

// Level::SpawnActor()에 의해 수행 -> Actor 생성이 완료된 시점
void Actor::DispatchInitialize()
{
    if (_initialized)
    {
        return;
    }

    _initialized = true;

    // Owner 세팅 수행
    const auto owner = shared_from_this();
    for (auto& component : _components)
    {
        component->_owner = owner;
    }

    // UE의 AActor::PreInitializeComponents() 역할...?
    Initialize();

    // UE의 AActor::InitializeComponents() 역할...?
    for (auto& component : _components)
    {
        component->Initialize();
    }
}

void Actor::DispatchBeginPlay()
{
    if (_begunPlay || _pendingDestroy)
    {
        return;
    }

    _begunPlay = true;

    // Component 준비 끝난 후 Actor BeginPlay 호출
    for (auto& component : _components)
    {
        component->BeginPlay();
    }

    // UE에선 ReceiveBeginPlay()
    BeginPlay();
}

void Actor::DispatchTick(double deltaTime)
{
    if (!_begunPlay || _pendingDestroy)
    {
        return;
    }

    // 여기서는 Tick을 먼저하자.
    // 예: Actor에서 위치 결정 후 Component에서 반영된 결과를 기반으로 처리
    // 참고: UE에선 Component가 독립적인 Tick을 수행할 수 있음
    Tick(deltaTime);

    for (auto& component : _components)
    {
        if (_pendingDestroy)
        {
            break;
        }

        component->Tick(deltaTime);
    }
}

void Actor::DispatchDraw()
{
    // Tick 도중 파괴 요청된 액터가 같은 프레임의 Draw에 참여하지 않도록
    if (!_begunPlay || _pendingDestroy)
    {
        return;
    }

    Draw();

    for (auto& component : _components)
    {
        if (_pendingDestroy)
        {
            break;
        }

        component->Draw();
    }
}

void Actor::DispatchEndPlay()
{
    // 파괴 요청 액터들도 EndPlay 호출돼야 함
    if (!_begunPlay)
    {
        return;
    }

    // 중복 종료 처리 방지
    _begunPlay = false;

    EndPlay();

    // 역순. 사실 엄밀히 따지면 컴포넌트 간 우선순위 도입하는 게...
    for (auto it = _components.rbegin(); it != _components.rend(); ++it)
    {
        (*it)->EndPlay();
    }
}

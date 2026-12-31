#pragma once

#include <memory>

#include <Core/Noncopyable.h>
#include <Core/Core.h>

class Actor;

class ENGINE_API ActorComponent 
    : private Noncopyable
{
    friend class Actor;

public:
    // 1회. 기본값 설정
    ActorComponent() = default;

    // 1회. C++ 자원 정리
    virtual ~ActorComponent() = default;

    std::shared_ptr<Actor> GetOwner() const
    {
        return _owner.lock();
    }

protected:
    // 1회. 소속 관계 설정, 컴포넌트 구성
    virtual void Initialize() {}

    // 1회. 게임플레이 시작
    virtual void BeginPlay() {}

    // 매 프레임. 게임 상태 갱신
    virtual void Tick(double deltaTime) {}

    // 매 렌더링 프레임. 렌더링 요청
    virtual void Draw() {}

    // 플레이를 시작했다면 종료 시 1회. 플레이 관련 정리
    virtual void EndPlay() {}

private:
    std::weak_ptr<Actor> _owner;
};
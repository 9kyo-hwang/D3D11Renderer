#pragma once

#include <memory>
#include <vector>
#include <type_traits>
#include <utility>

#include <Core/Noncopyable.h>
#include <Core/Core.h>
#include <GameFramework/Actor.h>

class ENGINE_API Level 
    : private Noncopyable
    , public std::enable_shared_from_this<Level>
{
    friend class Engine;

public:
    Level() = default;
    virtual ~Level() = default;

    template<typename T, typename... Args>
    std::shared_ptr<T> SpawnActor(Args&&... args) requires std::is_base_of_v<Actor, T>
    {
        if (_ended)
        {
            return nullptr;
        }

        auto actor = std::make_shared<T>(std::forward<Args>(args)...);
        
        actor->_level = shared_from_this();
        
        actor->DispatchInitialize();
        
        // 스폰 시점에는 "활성" 액터 목록에 들어가지 않음
        _pendingActors.push_back(actor);
        
        return actor;
    }

    template<typename T>
    std::shared_ptr<T> FindActor() const requires std::is_base_of_v<Actor, T>
    {
        // 활성 액터 목록 순회
        for (const auto& actor : _actors)
        {
            // 파괴 예정은 X
            if (actor->IsPendingDestroy())
            {
                continue;
            }

            if (auto result = std::dynamic_pointer_cast<T>(actor))
            {
                return result;
            }
        }

        return nullptr;
    }

protected:
    virtual void Initialize() {}
    virtual void BeginPlay() {}
    virtual void Tick(double deltaTime) {}
    virtual void Draw() {}
    virtual void EndPlay() {}

private:
    void DispatchInitialize();
    void DispatchBeginPlay();
    void DispatchTick(double deltaTime);
    void DispatchDraw();
    void DispatchEndPlay();

    // 객체 생성과 실행 목록 등록을 서로 다른 시점에 수행
    // 객체 배열 순회 중 생성/삭제 수행 시 iterator 무효화 버그가 터질 수 있기 때문
    void ProcessPendingActors();

    /*
    * 액터 추가/제거 처리
    * - Tick 도중 생성된 액터는 "다음 프레임"부터 실행
    * - 파괴를 요청한 액터는 이후 Tick과 Draw에서 제외
    * - 활성 액터 배열 변경은 갱신된 시점만 수행
    * - 생명주기 이벤트 도중 생성된 액터도 다음 처리 시점까지 대기
    */

private:
    std::vector<std::shared_ptr<Actor>> _actors;
    std::vector<std::shared_ptr<Actor>> _pendingActors;

    bool _begunPlay = false;
    bool _ended = false;
};
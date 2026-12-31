#pragma once

#include <memory>
#include <vector>
#include <stdexcept>
#include <utility>
#include <type_traits>

#include <Core/Noncopyable.h>
#include <Core/Core.h>
#include <Components/ActorComponent.h>

class Level;

class ENGINE_API Actor 
    : private Noncopyable
    , public std::enable_shared_from_this<Actor>
{
    friend class Level;

public:
    Actor();
    virtual ~Actor() = default; // 메모리 수명 종료. C++ 스마트 포인터에 의해 자동 호출

    // 본인의 파괴 요청(게임 코드에서 호출)
    void Destroy();

    inline bool IsPendingDestroy() const { return _pendingDestroy; }
    inline std::shared_ptr<Level> GetLevel() const { return _level.lock(); }

    // Actor가 소유한 Component 목록을 순회해 첫 번째로 일치하는 거 가져오기: O(N)
    template<typename T>
    std::shared_ptr<T> FindComponentByClass() const requires std::is_base_of_v<ActorComponent, T>
    {
        for (const auto& component : _components)
        {
            // SharedPtr 목록이므로 DynamicPointerCast
            if (auto result = std::dynamic_pointer_cast<T>(component))
            {
                return result;
            }
        }

        return nullptr;
    }

protected:
    template<typename T, typename... Args>
    std::shared_ptr<T> CreateDefaultSubobject(Args&&... args) requires std::is_base_of_v<ActorComponent, T>
    {
        if (_initialized)
        {
            throw std::logic_error("Default Components must be created during construction");
        }

        // Owner 생성은 여기서 X: 생성자에서 호출할 수 있도록
        auto component = std::make_shared<T>(std::forward<Args>(args)...);
        _components.push_back(component);
        return component;
    }

    // 사용자가 재정의하는 게임 로직
    virtual void Initialize() {}            
    virtual void BeginPlay() {} 
    virtual void Tick(double deltaTime) {}
    virtual void Draw() {}
    virtual void EndPlay() {}
    virtual void OnDestroyed() {}   // 명시적인 파괴 이벤트. Level의 제거 처리에 의해 호출

private:
    // 엔진이 반드시 수행해야 하는 작업
    void DispatchInitialize();
    void DispatchBeginPlay();
    void DispatchTick(double deltaTime);
    void DispatchDraw();
    void DispatchEndPlay();

private:
    std::weak_ptr<Level> _level;

    std::vector<std::shared_ptr<ActorComponent>> _components;

    bool _initialized = false;
    bool _begunPlay = false;
    bool _pendingDestroy = false;
};
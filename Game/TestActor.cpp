#include "TestActor.h"

TestActor::TestActor()
{
    CreateDefaultSubobject<TestComponent>();
}

void TestActor::Initialize()
{
    assert(GetLevel());

    std::cout << "TestActor::Initialize\n";
}

void TestActor::BeginPlay()
{
    auto component = FindComponentByClass<TestComponent>();
    assert(component);

    std::cout << "TestActor::BeginPlay\n";
}

void TestActor::Tick(double deltaTime)
{
    _elapsedTime += deltaTime;
    std::cout << "TestActor::Tick\tElapsedTime: " << _elapsedTime << "\n";

    if (_elapsedTime >= 3.0)
    {
        Destroy();
    }
}

void TestActor::Draw()
{
}

void TestActor::EndPlay()
{
    std::cout << "TestActor::EndPlay\n";
}

void TestActor::OnDestroyed()
{
    std::cout << "TestActor::OnDestroyed\n";
}

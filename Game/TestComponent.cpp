#include "TestComponent.h"

void TestComponent::Initialize()
{
    assert(GetOwner());

    std::cout << "TestComponent::Initialize\n";
}

void TestComponent::BeginPlay()
{
    std::cout << "TestComponent::BeginPlay\n";
}

void TestComponent::Tick(double deltaTime)
{
}

void TestComponent::Draw()
{
}

void TestComponent::EndPlay()
{
    std::cout << "TestComponent::EndPlay\n";
}

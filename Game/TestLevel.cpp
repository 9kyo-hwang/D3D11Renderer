#include "TestLevel.h"

void TestLevel::Initialize()
{
    std::cout << "TestLevel::Initialize\n";

    SpawnActor<TestActor>();
}

void TestLevel::BeginPlay()
{
    auto actor = FindActor<TestActor>();
    assert(actor);

    std::cout << "TestLevel::BeginPlay\n";
}

void TestLevel::Tick(double deltaTime)
{
}

void TestLevel::Draw()
{
}

void TestLevel::EndPlay()
{
    std::cout << "TestLevel::EndPlay\n";
}

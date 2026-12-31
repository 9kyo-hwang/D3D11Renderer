#pragma once

#include <GameFramework/Actor.h>
#include "TestComponent.h"

#include <cassert>
#include <iostream>

class TestActor : public Actor
{
public:
    TestActor();

protected:
    void Initialize() override;
    void BeginPlay() override;
    void Tick(double deltaTime) override;
    void Draw() override;
    void EndPlay() override;
    void OnDestroyed() override;

private:
    double _elapsedTime = 0.0;
};
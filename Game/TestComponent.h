#pragma once

#include <Components/ActorComponent.h>

#include <iostream>
#include <cassert>

class TestComponent : public ActorComponent
{
protected:
    void Initialize() override;
    void BeginPlay() override;
    void Tick(double deltaTime) override;
    void Draw() override;
    void EndPlay() override;
};
#pragma once

#include <Runtime/Level.h>
#include "TestActor.h"

#include <cassert>
#include <iostream>

class TestLevel : public Level
{
protected:
    void Initialize() override;
    void BeginPlay() override;
    void Tick(double deltaTime) override;
    void Draw() override;
    void EndPlay() override;
};
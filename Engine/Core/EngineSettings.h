#pragma once

#include <Platform/WindowDefinition.h>

struct EngineSettings
{
    WindowDefinition windowDefinition{ 1280, 720 };
    uint32_t maxFrameRate = 120;
    bool vsync = true;
};
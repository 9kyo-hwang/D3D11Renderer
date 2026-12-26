#pragma once

#include <cstdint>
#include <string>

struct WindowDefinition
{
    int32_t width = 0;
    int32_t height = 0;
    std::wstring title = L"CraftWindow";
};

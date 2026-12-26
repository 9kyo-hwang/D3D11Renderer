#pragma once

#include <cstdint>

namespace EMouseButtons
{
    enum Type
    {
        Left = 0,
        Middle,
        Right,
        Thumb01,
        Thumb02,

        Invalid,
    };
}

struct IApplicationMessageHandler
{
    virtual ~IApplicationMessageHandler() = default;

    virtual bool OnKeyDown(const int32_t keyCode, const uint32_t characterCode, const bool isRepeat)
    {
        return false;
    }

    virtual bool OnKeyUp(const int32_t keyCode, const uint32_t characterCode, const bool isRepeat)
    {
        return false;
    }

    virtual bool OnMouseDown(const EMouseButtons::Type Button)
    {
        return false;
    }

    virtual bool OnMouseUp(const EMouseButtons::Type Button)
    {
        return false;
    }

    virtual void OnWindowClose()
    {

    }

    virtual void OnOSPaint()
    {

    }

    virtual bool OnSizeChanged(const int32_t width, const int32_t height, bool wasMinimized = false)
    {
        return false;
    }
};
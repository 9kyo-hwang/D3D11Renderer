#pragma once

#include <Core/Noncopyable.h>

#include "D3D11/D3D11Device.h"
#include "D3D11/D3D11Viewport.h"

// 한 프레임의 렌더링 순서 결정: UE Renderer 모듈
class Renderer final
    : private Noncopyable
{
public:
    Renderer(HWND hwnd, bool vsync);
    ~Renderer();

    void Resize(UINT width, UINT height);
    void Draw();

private:
    // 멤버 선언 순서대로 생성하고 역순으로 파괴(C++ 멤버 쵝화 및 소멸 순서에 의해)
    // 이렇게 돼야 Viewport에서 D3D11Device를 참조로 들고 있어도 안전

    D3D11Device _device;
    D3D11Viewport _viewport;
    bool _vsync;
};


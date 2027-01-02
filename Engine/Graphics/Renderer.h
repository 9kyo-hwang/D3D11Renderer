#pragma once

#include <Core/Noncopyable.h>

#include "D3D11/D3D11Device.h"
#include "D3D11/D3D11Viewport.h"
#include "D3D11/D3D11PipelineState.h"

#include "StaticMeshResources.h"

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
    void BeginScene();
    void DrawScene();
    void EndScene();

private:
    // 멤버 선언 순서대로 생성하고 역순으로 파괴(C++ 멤버 쵝화 및 소멸 순서에 의해)
    // 이렇게 돼야 Viewport에서 D3D11Device를 참조로 들고 있어도 안전

    D3D11Device _device;        // 생성자에서 Device, DeviceContext 생성
    D3D11Viewport _viewport;    // 생성자에서 SwapChain 및 백버퍼 렌더 타겟 + 뷰포트 생성

    StaticMeshRenderData _triangle; // TEMP
    D3D11PipelineState _pipelineState;

    bool _vsync;
};

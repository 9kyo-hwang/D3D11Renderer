#include "Renderer.h"

namespace
{
    constexpr Vertex TriangleVertices[] =
    {
        { 0.0f,  0.5f, 0.0f },
        { 0.5f, -0.5f, 0.0f },
        { -0.5f, -0.5f, 0.0f }
    };

    constexpr uint32_t TriangleIndices[] =
    {
        0, 1, 2
    };
}

Renderer::Renderer(HWND hwnd, bool vsync)
    : _viewport(_device, hwnd)
    , _triangle(_device, TriangleVertices, TriangleIndices)
    , _pipelineState(_device)
    , _vsync(vsync)
{
}

Renderer::~Renderer()
{
    _device.GetContext()->ClearState();
}

void Renderer::Resize(UINT width, UINT height)
{
    _viewport.Resize(width, height);
}

// 렌더링 과정이 길어지면 BeginScene() - DrawScene() - EndScene()으로 분할
void Renderer::Draw()
{
    // 강의의 BeginScene: 화면에 그릴 준비(렌더 타겟 지정 및 뷰 클리어)
    ID3D11DeviceContext* context = _device.GetContext();
    ID3D11RenderTargetView* target = _viewport.GetRenderTarget();
    const D3D11_VIEWPORT& rasterViewport = _viewport.GetRasterViewport();

    // FlipModel의 경우 Present 후 BackBuffer 바인딩이 해제될 수 있어
    // 다음 프레임에 렌더 타겟을 다시 바인딩해줘야 함
    context->OMSetRenderTargets(1, &target, nullptr);
    context->RSSetViewports(1, &rasterViewport);

    constexpr float clearColor[] = { 0.03f, 0.15f, 0.32f, 1.0f };
    context->ClearRenderTargetView(target, clearColor);

    // 다음 실습에서 정점 버퍼와 셰이더를 바인딩하고 Draw(3, 0)을 호출할 자리.

    // 강의의 EndScene: 렌더링 결과 표시(버퍼 교환)
    _viewport.Present(_vsync);
}

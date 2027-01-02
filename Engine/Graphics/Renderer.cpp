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

void Renderer::Draw()
{
    BeginScene();
    DrawScene();
    EndScene();
}

// 화면에 그릴 준비(렌더 타겟 지정 및 뷰 클리어)
void Renderer::BeginScene()
{
    ID3D11DeviceContext* context = _device.GetContext();
    ID3D11RenderTargetView* target = _viewport.GetRenderTarget();
    const D3D11_VIEWPORT& rasterViewport = _viewport.GetRasterViewport();

    // FlipModel의 경우 Present 후 BackBuffer 바인딩이 해제될 수 있어
    // 다음 프레임에 렌더 타겟을 다시 바인딩해줘야 함
    context->OMSetRenderTargets(1, &target, nullptr);
    context->RSSetViewports(1, &rasterViewport);

    constexpr float clearColor[] = { 0.03f, 0.15f, 0.32f, 1.0f };
    context->ClearRenderTargetView(target, clearColor);
}

// 파이프라인 상태 객체들 바인딩 + 정점 버퍼와 셰이더 바인딩 + Draw 호출
void Renderer::DrawScene()
{
    ID3D11DeviceContext* context = _device.GetContext();

    _pipelineState.Bind(context);

    const D3D11Buffer& vertexBuffer = _triangle.GetVertexBuffer();
    const D3D11Buffer& indexBuffer = _triangle.GetIndexBuffer();

    ID3D11Buffer* buffer = vertexBuffer.GetBuffer();
    const UINT stride = vertexBuffer.GetStride();
    const UINT offset = 0;

    // 지금은 uint32_t 인덱스만 지원 -> DXGI_FORMAT_R32_UINT 고정
    // 추후 UE처럼 16비트 인덱스를 지원하려면 IndexBuffer Stride 확인 필요
    context->IASetVertexBuffers(0, 1, &buffer, &stride, &offset);
    context->IASetIndexBuffer(indexBuffer.GetBuffer(), DXGI_FORMAT_R32_UINT, 0);

    // Submesh 도입되면 submesh의 인덱스 개수, 시작 인덱스, 베이스 정점을 넘기는 식으로 수정하면 됨
    context->DrawIndexed(indexBuffer.GetElementCount(), 0, 0);
}

// 렌더링 결과 표시(버퍼 교환)
void Renderer::EndScene()
{
    _viewport.Present(_vsync);
}

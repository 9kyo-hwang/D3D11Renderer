#pragma once

#include <Core/Noncopyable.h>
#include "D3D11Util.h"

#include <d3d11.h>
#include <dxgi1_2.h>

class D3D11Device;

// Window에 종속된 출력 리소스 관리: UE FD3D11Viewport
class D3D11Viewport final 
    : private Noncopyable
{
public:
    D3D11Viewport(D3D11Device& device, HWND hwnd);

    void Resize(UINT width, UINT height);
    void Present(bool vsync);

    inline ID3D11RenderTargetView* GetRenderTarget() const { return _renderTarget.Get(); }
    inline const D3D11_VIEWPORT& GetRasterViewport() const { return _rasterViewport; }

private:
    void CreateBackBufferView();

private:
    D3D11Device& _device;

    ComPtr<IDXGISwapChain1> _swapChain;
    ComPtr<ID3D11RenderTargetView> _renderTarget;

    // 래스터라이저에서 사용할 화면 영역과 깊이 범위 지정
    D3D11_VIEWPORT _rasterViewport{};
};


#include "D3D11Viewport.h"
#include "D3D11Device.h"

// CreateDXGIFactory() 대신 이미 생성된 Device로부터 연관된 Factory Get
D3D11Viewport::D3D11Viewport(D3D11Device& device, HWND hwnd)
    : _device(device)
{
    // D3D11이 선택한 장치와 같은 어댑터의 팩토리를 사용한다.
    ComPtr<IDXGIDevice> dxgiDevice;
    ComPtr<IDXGIAdapter> adapter;
    ComPtr<IDXGIFactory2> factory;

    ThrowIfFailed(device.GetDevice()->QueryInterface(
        IID_PPV_ARGS(dxgiDevice.GetAddressOf())
    ), L"QueryInterface(IDXGIDevice)");

    ThrowIfFailed(dxgiDevice->GetAdapter(
        adapter.GetAddressOf()
    ), L"GetAdapter");

    ThrowIfFailed(adapter->GetParent(
        IID_PPV_ARGS(factory.GetAddressOf())
    ), L"GetParent(IDXGIFactory2)");

    DXGI_SWAP_CHAIN_DESC1 desc{};
    desc.Format = DXGI_FORMAT_R8G8B8A8_UNORM;
    desc.SampleDesc = { 1, 0 }; // FlipModel인 경우 MSAA 직접 지원 X -> 별도 MSAA 렌더 타겟 생성
    desc.BufferUsage = DXGI_USAGE_RENDER_TARGET_OUTPUT;
    desc.BufferCount = 2;
    desc.SwapEffect = DXGI_SWAP_EFFECT_FLIP_DISCARD;

    // 해당 API는 Width, Height를 0으로 두면 DXGI가 HWND에서 초기 크기를 얻는다.
    ThrowIfFailed(factory->CreateSwapChainForHwnd(
        device.GetDevice(), 
        hwnd, 
        &desc,
        nullptr, 
        nullptr, 
        _swapChain.GetAddressOf()
    ), L"CreateSwapChainForHwnd");
    
    ThrowIfFailed(factory->MakeWindowAssociation(
        hwnd, 
        DXGI_MWA_NO_ALT_ENTER
    ), L"MakeWindowAssociation");

    CreateBackBufferView();
}

void D3D11Viewport::CreateBackBufferView()
{
    // SawpChain - BackBuffer(Texture2D) <- RTV 참조 구조라 
    // 지역 변수로 소멸해도 리소스 유지

    ComPtr<ID3D11Texture2D> backBuffer;
    ThrowIfFailed(_swapChain->GetBuffer(
        0, 
        IID_PPV_ARGS(backBuffer.GetAddressOf())
    ), L"GetBuffer");

    ThrowIfFailed(_device.GetDevice()->CreateRenderTargetView(
        backBuffer.Get(), 
        nullptr,
        _renderTarget.GetAddressOf()
    ), L"CreateRenderTargetView");

    D3D11_TEXTURE2D_DESC desc{};
    backBuffer->GetDesc(&desc);

    _rasterViewport = { 0.0f, 0.0f, static_cast<float>(desc.Width), static_cast<float>(desc.Height), 0.0f, 1.0f };
}

void D3D11Viewport::Resize(UINT width, UINT height)
{
    if (width == 0 || height == 0 
        || (width == static_cast<UINT>(_rasterViewport.Width) 
            && height == static_cast<UINT>(_rasterViewport.Height)))
    {
        return;
    }

    // 현재 백 버퍼를 참조하는 곳은 OM 바인딩과 RTV뿐이다.
    _device.GetContext()->OMSetRenderTargets(0, nullptr, nullptr);
    _renderTarget.Reset();
    ThrowIfFailed(_swapChain->ResizeBuffers(
        0, 
        width, 
        height, 
        DXGI_FORMAT_UNKNOWN, 
        0
    ), L"ResizeBuffers");

    CreateBackBufferView();
}

void D3D11Viewport::Present(bool vsync)
{
    const HRESULT result = _swapChain->Present(vsync ? 1 : 0, 0);
    if (result == DXGI_ERROR_DEVICE_REMOVED || result == DXGI_ERROR_DEVICE_RESET)
    {
        ThrowIfFailed(
            _device.GetDevice()->GetDeviceRemovedReason()
            , L"Present / GetDeviceRemovedReason");
    }

    ThrowIfFailed(result, L"Present");
}

#pragma once

#include <Core/Noncopyable.h>
#include "D3D11Util.h"

#include <d3d11.h>

/**
* 엔진 초기화 시 생성, Level 전환 시 유지
* Window 크기 변경 시 유지, 새 Window 추가 시 공유 가능
* 장치 Lost 후 복구 시 재생성, 엔진 종료 시 해제
*/

// Device 및 DeviceContext 관리: FD3D11DynamicRHI 일부
class D3D11Device final
    : private Noncopyable
{
public:
    D3D11Device();

    inline ID3D11Device* GetDevice() const { return _device.Get(); }
    inline ID3D11DeviceContext* GetContext() const { return _context.Get(); }

private:
    // GPU 리소스 생성(Buffer, Texture2D, VertexShader, RTV, PixelShader, ...)
    ComPtr<ID3D11Device> _device; 
    
    // GPU 커맨드 제출(IASetVertexBuffers, OMSetRenderTarets, VSSetShader, Draw, ...)
    ComPtr<ID3D11DeviceContext> _context;
};


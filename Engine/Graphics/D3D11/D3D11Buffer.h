#pragma once

#include <Core/Noncopyable.h>

#include "D3D11Util.h"

#include <d3d11.h>
#include <span>

class D3D11Device;

class D3D11Buffer final
    : private Noncopyable
{
public:
    D3D11Buffer(D3D11Device& device, D3D11_BIND_FLAG bindFlag, std::span<const std::byte> data, UINT stride);

    inline ID3D11Buffer* GetBuffer() const { return _buffer.Get(); }
    inline UINT GetSize() const { return _size; }                       // 전체 바이트 크기
    inline UINT GetStride() const { return _stride; }                   // 원소 하나 바이트 크기
    inline UINT GetElementCount() const { return _size / _stride; }     // 전체 원소 개수

private:
    ComPtr<ID3D11Buffer> _buffer;

    UINT _size;
    UINT _stride;
};
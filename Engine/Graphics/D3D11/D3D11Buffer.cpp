#include "D3D11Buffer.h"

#include "D3D11Device.h"

#include <climits>
#include <stdexcept>

// CreateBuffer()가 연속된 메모리 데이터(void*, 바이트 배열)를 받으므로 span 처리
D3D11Buffer::D3D11Buffer(D3D11Device& device, D3D11_BIND_FLAG bindFlag, std::span<const std::byte> data, UINT stride)
{
    const size_t size = data.size_bytes();

    if (data.empty() || stride == 0 || size % stride != 0)
    {
        throw std::invalid_argument("Invalid D3D11 buffer data");
    }

    if (size > UINT_MAX)
    {
        throw std::length_error("D3D11 buffer size exceeds UINT_MAX");
    }

    _size = static_cast<UINT>(size);
    _stride = stride;

    D3D11_BUFFER_DESC desc{};
    desc.ByteWidth = _size;
    desc.Usage = D3D11_USAGE_DEFAULT;
    desc.BindFlags = bindFlag;
    desc.CPUAccessFlags = 0;
    desc.MiscFlags = 0;
    desc.StructureByteStride = 0;   // Structured Buffer 원소 크기. 일반적으로 0

    D3D11_SUBRESOURCE_DATA initialData{};
    initialData.pSysMem = data.data();

    ThrowIfFailed(device.GetDevice()->CreateBuffer(
        &desc,
        &initialData,
        _buffer.GetAddressOf()
    ), L"CreateBuffer");
}

#pragma once

#include <Core/Noncopyable.h>

#include "D3D11Util.h"

#include <d3d11.h>

class D3D11Device;

/*
FGraphicsPipelineStateInitializer
 ├── BoundShaderState
 ├── PrimitiveType
 ├── RasterizerState
 ├── BlendState
 └── DepthStencilState

FD3D11BoundShaderState
 ├── InputLayout
 ├── VertexShader
 ├── PixelShader
 └── GeometryShader
*/

// UE의 Graphics Pipeline 설정 + D3D11 BoundShaderState 단순화.
// 지금은 VS, PS, InputLayout, PrimitiveTopology만 관리
class D3D11PipelineState final
    : private Noncopyable
{
public:
    explicit D3D11PipelineState(D3D11Device& device);

    void Bind(ID3D11DeviceContext* context) const;

private:
    ComPtr<ID3D11VertexShader> _vertexShader;
    ComPtr<ID3D11PixelShader> _pixelShader;
    ComPtr<ID3D11InputLayout> _inputLayout;

    D3D11_PRIMITIVE_TOPOLOGY _primitiveTopology = D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST;
};

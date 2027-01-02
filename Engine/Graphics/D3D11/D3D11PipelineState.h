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

// UE는 2종류의 파이프라인 객체가 있지만, 지금은 VS/PS/InputLayout/Topology 4개만 차용
class D3D11PipelineState final
    : private Noncopyable
{
public:
    explicit D3D11PipelineState(D3D11Device& device);

    // Bind는 다음 커밋에서 추가

private:
    ComPtr<ID3D11VertexShader> _vertexShader;
    ComPtr<ID3D11PixelShader> _pixelShader;
    ComPtr<ID3D11InputLayout> _inputLayout;

    D3D11_PRIMITIVE_TOPOLOGY _primitiveTopology = D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST;
};

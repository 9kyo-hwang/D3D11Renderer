#pragma once

#include <Core/Noncopyable.h>

#include "VertexDeclaration.h"
#include "D3D11/D3D11Buffer.h"

#include <cstdint>
#include <span>

class D3D11Device;

class StaticMeshRenderData final
    : private Noncopyable
{
public:
    // StaticMeshRenderData는 어떤 데이터를 어떤 용도의 버퍼에 넣을지 인지
    // D3D11Buffer가 전달받은 정보를 통해 D3D11 버퍼 생성
    // => SubMesh가 추가돼도 D3D11Buffer는 수정될 일 없음
    StaticMeshRenderData(D3D11Device& device, std::span<const Vertex> vertices, std::span<const uint32_t> indices);

    inline const D3D11Buffer& GetVertexBuffer() const { return _vertexBuffer; }
    inline const D3D11Buffer& GetIndexBuffer() const { return _indexBuffer; }

private:
    D3D11Buffer _vertexBuffer;
    D3D11Buffer _indexBuffer;
};
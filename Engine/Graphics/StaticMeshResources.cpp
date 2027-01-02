#include "StaticMeshResources.h"

StaticMeshRenderData::StaticMeshRenderData(D3D11Device& device, std::span<const Vertex> vertices, std::span<const uint32_t> indices)
    : _vertexBuffer(device, D3D11_BIND_VERTEX_BUFFER, std::as_bytes(vertices), sizeof(Vertex))
    , _indexBuffer(device, D3D11_BIND_INDEX_BUFFER, std::as_bytes(indices), sizeof(uint32_t))
{

}

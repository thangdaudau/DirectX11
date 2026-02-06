#include "Buffer.h"

namespace Core {


VertexBuffer::VertexBuffer(
    Direct3D *direct3D,
    const void *data,
    uint32_t count,
    uint32_t stride,
    D3D11_USAGE usage
)
:   m_direct3D(direct3D),
    m_vertexCount(count),
    m_stride(stride)
{
    CD3D11_BUFFER_DESC bufferInfo(
        m_vertexCount * m_stride,
        D3D11_BIND_VERTEX_BUFFER, 
        usage
    );
    if (usage == D3D11_USAGE_DYNAMIC)
    {
        bufferInfo.CPUAccessFlags = D3D11_CPU_ACCESS_WRITE;
    }

    D3D11_SUBRESOURCE_DATA resourceData{};
    resourceData.pSysMem = data;

    if (FAILED(m_direct3D->GetDevice()->CreateBuffer(
        &bufferInfo,
        data != nullptr ? &resourceData : nullptr,
        &m_buffer)))
    {
        CORE_ERROR("D3D11: Failed to create vertex buffer");
    }
}

void VertexBuffer::Bind(uint32_t slot) const
{
    const uint32_t offset = 0;
    m_direct3D->GetContext()->IASetVertexBuffers(slot, 1, m_buffer.GetAddressOf(), &m_stride, &offset);
}

void VertexBuffer::Update(const void *data, uint32_t count) const
{
    D3D11_MAPPED_SUBRESOURCE mappedResource;
    auto context = m_direct3D->GetContext();
    
    // Map: Khóa buffer để ghi
    if (SUCCEEDED(context->Map(m_buffer.Get(), 0, D3D11_MAP_WRITE_DISCARD, 0, &mappedResource)))
    {
        memcpy(mappedResource.pData, data, count * m_stride);
        // Unmap: Mở khóa để GPU dùng
        context->Unmap(m_buffer.Get(), 0);
    } else {
        CORE_ERROR("D3D11: Failed to lock vertex buffer");
    }
}

IndexBuffer::IndexBuffer(
    Direct3D *direct3D,
    const void *data,
    uint32_t count)
:   m_direct3D(direct3D),
    m_indexCount(count)
{
    CD3D11_BUFFER_DESC bufferInfor(
        m_indexCount * sizeof(uint32_t),
        D3D11_BIND_INDEX_BUFFER,
        D3D11_USAGE_IMMUTABLE
    );

    D3D11_SUBRESOURCE_DATA resourceData{};
    resourceData.pSysMem = data;

    if (FAILED(m_direct3D->GetDevice()->CreateBuffer(
        &bufferInfor,
        &resourceData,
        &m_buffer)))
    {
        CORE_ERROR("D3D11: Failed to create index buffer");
    }
}

void IndexBuffer::Bind() const
{
    m_direct3D->GetContext()->IASetIndexBuffer(m_buffer.Get(), DXGI_FORMAT_R32_UINT, 0);
}

} // namespace Core
#pragma once

#include "render/Buffer.h" 

namespace Core
{

class Mesh
{
public:
    Mesh(const std::string& name, Scope<VertexBuffer>&& vb, Scope<IndexBuffer>&& ib)
        : m_name(name), m_vertexBuffer(std::move(vb)), m_indexBuffer(std::move(ib))
    {}

    VertexBuffer* GetVertexBuffer() const { return m_vertexBuffer.get(); }
    IndexBuffer* GetIndexBuffer() const { return m_indexBuffer.get(); }

    bool HasIndexBuffer() const { return m_indexBuffer != nullptr; }

    uint32_t GetDrawCount() const 
    {
        if (m_indexBuffer) return m_indexBuffer->GetIndexCount();
        return m_vertexBuffer->GetVertexCount();
    }

    const std::string& GetName() const { return m_name; }

private:
    std::string m_name;
    Scope<VertexBuffer> m_vertexBuffer;
    Scope<IndexBuffer> m_indexBuffer;
};

} // namespace Core
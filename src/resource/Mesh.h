#pragma once

#include "render/Buffer.h" 

namespace Core
{

class Mesh
{
public:
    Mesh(const std::string& name, std::unique_ptr<VertexBuffer>&& vb, std::unique_ptr<IndexBuffer>&& ib)
        : m_name(name), m_vertexBuffer(std::move(vb)), m_indexBuffer(std::move(ib))
    {}

    VertexBuffer* GetVertexBuffer() const { return m_vertexBuffer.get(); }
    IndexBuffer* GetIndexBuffer() const { return m_indexBuffer.get(); }

    bool HasIndexBuffer() const { return m_indexBuffer != nullptr; }

    const std::string& GetName() const { return m_name; }

private:
    std::string m_name;
    std::unique_ptr<VertexBuffer> m_vertexBuffer;
    std::unique_ptr<IndexBuffer> m_indexBuffer;
};

} // namespace Core
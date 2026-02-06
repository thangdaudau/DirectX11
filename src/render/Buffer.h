#pragma once

#include "Direct3D.h"

namespace Core
{

class InputLayout
{
public:
    InputLayout(
        Direct3D* direct3D,
        ID3DBlob* vertexShaderBlob,
        const std::vector<D3D11_INPUT_ELEMENT_DESC>& elementDescs)
    {
        if (FAILED(direct3D->GetDevice()->CreateInputLayout(
            elementDescs.data(),
            (uint32_t)elementDescs.size(),
            vertexShaderBlob->GetBufferPointer(),
            vertexShaderBlob->GetBufferSize(),
            &m_layout
        ))) {
            CORE_ERROR("D3D11: Failed to create input layout");
        }
    }
    
    ID3D11InputLayout* GetLayout() const { return m_layout.Get(); };
    
private:
    ComPtr<ID3D11InputLayout> m_layout = nullptr;

};



class VertexBuffer 
{
public:
    VertexBuffer(
        Direct3D* direct3D,
        const void* data,
        uint32_t count,
        uint32_t stride,
        D3D11_USAGE usage = D3D11_USAGE_IMMUTABLE
    );

    void Bind(uint32_t slot) const;
    void Update(const void* data, uint32_t count) const;

    // ID3D11Buffer* GetBuffer() const { return m_buffer.Get(); };
    uint32_t GetVertexCount() const { return m_vertexCount; };
    uint32_t GetStride() const { return m_stride; };

private:
    Direct3D* m_direct3D;
    ComPtr<ID3D11Buffer> m_buffer = nullptr;
    uint32_t m_vertexCount;
    uint32_t m_stride;
};



class IndexBuffer
{
public:
    IndexBuffer(
        Direct3D* direct3D,
        const void* data,
        uint32_t count);

    void Bind() const;

    // ID3D11Buffer* GetBuffer() const { return m_buffer.Get(); }
    uint32_t GetIndexCount() const { return m_indexCount; }

private:
    Direct3D* m_direct3D;
    ComPtr<ID3D11Buffer> m_buffer = nullptr;
    uint32_t m_indexCount;
};



template<typename T>
class ConstantBuffer
{
public:
    ConstantBuffer(Direct3D* direct3D): m_direct3D(direct3D)
    {
        static_assert((sizeof(T) % 16) == 0, "Constant Buffer struct size must be 16-byte aligned!");

        D3D11_BUFFER_DESC desc = {};
        desc.Usage = D3D11_USAGE_DYNAMIC; // Để CPU update liên tục mỗi frame
        desc.ByteWidth = sizeof(T);
        desc.BindFlags = D3D11_BIND_CONSTANT_BUFFER;
        desc.CPUAccessFlags = D3D11_CPU_ACCESS_WRITE; // Cho phép CPU ghi đè

        if (FAILED(direct3D->GetDevice()->CreateBuffer(&desc, nullptr, &m_buffer)))
        {
            CORE_ERROR("D3D11: Failed to create constant buffer");
        }
    }

    void Update(const T& data)
    {
        D3D11_MAPPED_SUBRESOURCE mappedResource;
        auto context = m_direct3D->GetContext();
        
        // Map: Khóa buffer để ghi
        if (SUCCEEDED(context->Map(m_buffer.Get(), 0, D3D11_MAP_WRITE_DISCARD, 0, &mappedResource)))
        {
            memcpy(mappedResource.pData, &data, sizeof(T));
            // Unmap: Mở khóa để GPU dùng
            context->Unmap(m_buffer.Get(), 0);
        } else {
            CORE_ERROR("D3D11: Failed to lock constant buffer");
        }
    }

    // Bind vào Vertex Shader
    void BindVS(uint32_t slot)
    {
        m_direct3D->GetContext()->VSSetConstantBuffers(slot, 1, m_buffer.GetAddressOf());
    }

    // Bind vào Pixel Shader (nếu cần đổi màu, ánh sáng...)
    void BindPS(uint32_t slot)
    {
        m_direct3D->GetContext()->PSSetConstantBuffers(slot, 1, m_buffer.GetAddressOf());
    }

private:
    Direct3D* m_direct3D;
    ComPtr<ID3D11Buffer> m_buffer = nullptr;
};

} // namespace Core
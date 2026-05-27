#pragma once

namespace Core
{

struct MaterialData // Pixel Shader slot 0
{
    // Ambient đến từ màu của ánh sáng (light), không phải vật
    DirectX::XMFLOAT3 Diffuse  = { 0.8f, 0.8f, 0.8f };   // Màu sắc của vật thể dưới ánh sáng trắng
    float Alpha = 1.0f;
    DirectX::XMFLOAT3 Specular = { 0.5f, 0.5f, 0.5f };
    float Shininess = 128.0f;
};

class Material
{
public:
    Material(UUID vsHandle, UUID psHandle) 
        : m_vsHandle(vsHandle), m_psHandle(psHandle) {}

    UUID GetVertexShaderHandle() const { return m_vsHandle; }
    UUID GetPixelShaderHandle() const { return m_psHandle; }
    
    void SetData(const MaterialData& data) { m_data = data; }
    const MaterialData& GetData() const { return m_data; }

    // Setter helpers
    void SetDiffuse(float r, float g, float b) { m_data.Diffuse = { r, g, b }; }
    void SetAlpha(float a) { m_data.Alpha = a; }
    void SetSpecular(float r, float g, float b) { m_data.Specular = { r, g, b }; }
    void SetShininess(float s) { m_data.Shininess = s; }

private:
    UUID m_vsHandle;
    UUID m_psHandle;
    MaterialData m_data;
};

} // namespace Core
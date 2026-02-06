#pragma once

#include "memory/AssetHandle.h"

namespace Core
{

struct MaterialData // Pixel Shader slot 0
{
    DirectX::XMFLOAT4 Ambient  = { 0.25f, 0.25f, 0.25f, 1.0f };
    DirectX::XMFLOAT4 Diffuse  = { 0.8f, 0.8f, 0.8f, 1.0f };
    DirectX::XMFLOAT4 Specular = { 0.5f, 0.5f, 0.5f, 1.0f };
    float Shininess = 128.0f;
    float _padMaterial[3] = {}; // Padding cho đủ 16 bytes align
};

class Material
{
public:
    Material(AssetHandle vsHandle, AssetHandle psHandle) 
        : m_vsHandle(vsHandle), m_psHandle(psHandle) {}

    AssetHandle GetVertexShader() const { return m_vsHandle; }
    AssetHandle GetPixelShader() const { return m_psHandle; }
    
    void SetData(const MaterialData& data) { m_data = data; }
    const MaterialData& GetData() const { return m_data; }

    // Setter helpers
    void SetAmBient(float r, float g, float b) { m_data.Ambient = { r, g, b, 1.0f }; }
    void SetDiffuse(float r, float g, float b) { m_data.Diffuse = { r, g, b, 1.0f }; }
    void SetSpecular(float r, float g, float b) { m_data.Specular = { r, g, b, 1.0f }; }
    void SetShininess(float s) { m_data.Shininess = s; }

private:
    AssetHandle m_vsHandle;
    AssetHandle m_psHandle;
    MaterialData m_data;
};

} // namespace Core
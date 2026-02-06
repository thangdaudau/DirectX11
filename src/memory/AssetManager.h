#pragma once

#include "AssetHandle.h"
#include "render/Shader.h"

#include "resource/Mesh.h"
#include "resource/Material.h"

namespace Core
{

class AssetManager
{
public:
    static void Init(Direct3D* direct3D);
    static void Shutdown();

    static AssetHandle CreateMesh(const std::string& name, const void* vertices, uint32_t vSize, const void* indices, uint32_t iSize, uint32_t stride);
    static Mesh* GetMesh(AssetHandle handle);

    static AssetHandle GetVertexShader(const std::wstring& path);
    static AssetHandle GetPixelShader(const std::wstring& path);
    
    static VertexShader* GetVertexShaderPtr(AssetHandle handle);
    static PixelShader* GetPixelShaderPtr(AssetHandle handle);

    static AssetHandle CreateMaterial(AssetHandle vsHandle, AssetHandle psHandle);
    static Material* GetMaterial(AssetHandle handle);

private:
    static AssetHandle GenerateAssetHandle();

    static Direct3D* s_direct3D;

    // Kho chứa hàng
    static std::unordered_map<AssetHandle, Scope<Mesh>> s_meshes;
    static std::unordered_map<AssetHandle, Scope<Material>> s_materials;
    
    // Kho Shader & Pipeline
    static std::unordered_map<AssetHandle, Scope<VertexShader>> s_vertexShaders;
    static std::unordered_map<AssetHandle, Scope<PixelShader>> s_pixelShaders;

    // Cache đường dẫn để không load trùng (Path -> Handle)
    static std::unordered_map<std::wstring, AssetHandle> s_shaderCache;
};

} // namespace Core
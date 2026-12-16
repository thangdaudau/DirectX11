#pragma once

#include "AssetHandle.h"
#include "render/Shader.h"
#include "render/Material.h"

#include "resource/Mesh.h"

namespace Core
{

class AssetManager
{
public:
    static void Init(Direct3D* direct3D);
    static void Shutdown();

    static AssetHandle CreateMesh(const std::string& name, const void* vertices, uint32_t vSize, const void* indices, uint32_t iSize, uint32_t vertexStride);
    static Mesh* GetMesh(AssetHandle handle);

    static AssetHandle GetVertexShader(const std::filesystem::path& path);
    static AssetHandle GetPixelShader(const std::filesystem::path& path);
    
    static VertexShader* GetVertexShaderPtr(AssetHandle handle);
    static PixelShader* GetPixelShaderPtr(AssetHandle handle);

    static AssetHandle CreateMaterial(AssetHandle vertexShaderHandle, AssetHandle pixelShaderHandle);
    static Material* GetMaterial(AssetHandle handle);

private:
    static Direct3D* s_direct3D;

    // Kho chứa hàng
    static std::unordered_map<AssetHandle, std::unique_ptr<Mesh>> s_meshes;
    static std::unordered_map<AssetHandle, std::unique_ptr<Material>> s_materials;
    
    // Kho Shader & Pipeline
    static std::unordered_map<AssetHandle, std::unique_ptr<VertexShader>> s_vertexShaders;
    static std::unordered_map<AssetHandle, std::unique_ptr<PixelShader>> s_pixelShaders;

    // Cache đường dẫn để không load trùng (Path -> Handle)
    static std::unordered_map<std::filesystem::path, AssetHandle> s_shaderCache;
};

} // namespace Core
#include "AssetManager.h"
#include "render/Buffer.h" 

namespace Core {

Direct3D* AssetManager::s_direct3D = nullptr;
std::unordered_map<AssetHandle, std::unique_ptr<Mesh>> AssetManager::s_meshes;
std::unordered_map<AssetHandle, std::unique_ptr<Material>> AssetManager::s_materials;
std::unordered_map<AssetHandle, std::unique_ptr<VertexShader>> AssetManager::s_vertexShaders;
std::unordered_map<AssetHandle, std::unique_ptr<PixelShader>> AssetManager::s_pixelShaders;
std::unordered_map<std::filesystem::path, AssetHandle> AssetManager::s_shaderCache;

void AssetManager::Init(Direct3D* direct3D)
{
    s_direct3D = direct3D;
}

void AssetManager::Shutdown()
{
    s_meshes.clear();
    s_materials.clear();
    s_vertexShaders.clear();
    s_pixelShaders.clear();
    s_shaderCache.clear();
}

// --- MESH IMPL ---
AssetHandle AssetManager::CreateMesh(const std::string& name, const void* vertices, uint32_t vSize, const void* indices, uint32_t iSize, uint32_t vertexStride)
{
    // Tạo Buffer
    auto vb = std::make_unique<VertexBuffer>(s_direct3D, vertices, vSize, vertexStride);
    auto ib = indices != nullptr ? std::make_unique<IndexBuffer>(s_direct3D, indices, iSize) : nullptr;
    
    // Tạo Mesh
    auto mesh = std::make_unique<Mesh>(name, std::move(vb), std::move(ib));
    
    // Cấp thẻ bài
    AssetHandle handle;
    s_meshes[handle] = std::move(mesh);
    return handle;
}

Mesh* AssetManager::GetMesh(AssetHandle handle)
{
    if (s_meshes.find(handle) != s_meshes.end())
        return s_meshes[handle].get();
    return nullptr;
}

// --- SHADER IMPL ---
AssetHandle AssetManager::GetVertexShader(const std::filesystem::path& path)
{
    // Kiểm tra cache
    if (s_shaderCache.find(path) != s_shaderCache.end())
        return s_shaderCache[path];

    // Load mới
    auto shader = std::make_unique<VertexShader>(s_direct3D, path);
    AssetHandle handle;
    s_vertexShaders[handle] = std::move(shader);
    s_shaderCache[path] = handle; // Lưu cache
    return handle;
}

VertexShader* AssetManager::GetVertexShaderPtr(AssetHandle handle)
{
    if (s_vertexShaders.find(handle) != s_vertexShaders.end())
        return s_vertexShaders[handle].get();
    return nullptr;
}

AssetHandle AssetManager::GetPixelShader(const std::filesystem::path& path)
{
    if (s_shaderCache.find(path) != s_shaderCache.end())
        return s_shaderCache[path];

    auto shader = std::make_unique<PixelShader>(s_direct3D, path);
    AssetHandle handle;
    
    s_pixelShaders[handle] = std::move(shader);
    s_shaderCache[path] = handle;
    return handle;
}

PixelShader* AssetManager::GetPixelShaderPtr(AssetHandle handle)
{
    if (s_pixelShaders.find(handle) != s_pixelShaders.end())
        return s_pixelShaders[handle].get();
    return nullptr;
}



// --- MATERIAL IMPL ---
AssetHandle AssetManager::CreateMaterial(AssetHandle vertexShaderHandle, AssetHandle pixelShaderHandle)
{
    auto material = std::make_unique<Material>(vertexShaderHandle, pixelShaderHandle);
    AssetHandle handle;
    s_materials[handle] = std::move(material);
    return handle;
}

Material* AssetManager::GetMaterial(AssetHandle handle)
{
    if (s_materials.find(handle) != s_materials.end())
        return s_materials[handle].get();
    return nullptr;
}

} // namespace Core
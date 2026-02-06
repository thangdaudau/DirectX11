#include "AssetManager.h"
#include "render/Buffer.h" 

namespace Core {

Direct3D* AssetManager::s_direct3D = nullptr;
std::unordered_map<AssetHandle, Scope<Mesh>> AssetManager::s_meshes;
std::unordered_map<AssetHandle, Scope<Material>> AssetManager::s_materials;
std::unordered_map<AssetHandle, Scope<VertexShader>> AssetManager::s_vertexShaders;
std::unordered_map<AssetHandle, Scope<PixelShader>> AssetManager::s_pixelShaders;
std::unordered_map<std::wstring, AssetHandle> AssetManager::s_shaderCache;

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

AssetHandle AssetManager::GenerateAssetHandle()
{
    static std::random_device rd;
    static std::mt19937_64 eng(rd());
    static std::uniform_int_distribution<uint64_t> dist;
    return dist(eng);
}

// --- MESH IMPL ---
AssetHandle AssetManager::CreateMesh(const std::string& name, const void* vertices, uint32_t vSize, const void* indices, uint32_t iSize, uint32_t stride)
{
    // Tạo Buffer
    auto vb = CreateScope<VertexBuffer>(s_direct3D, vertices, vSize, stride);
    auto ib = indices != nullptr ? CreateScope<IndexBuffer>(s_direct3D, indices, iSize) : nullptr;
    
    // Tạo Mesh
    auto mesh = CreateScope<Mesh>(name, std::move(vb), std::move(ib));
    
    // Cấp thẻ bài
    AssetHandle handle = GenerateAssetHandle();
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
AssetHandle AssetManager::GetVertexShader(const std::wstring& path)
{
    // Kiểm tra cache
    if (s_shaderCache.find(path) != s_shaderCache.end())
        return s_shaderCache[path];

    // Load mới
    auto shader = CreateScope<VertexShader>(s_direct3D, path);
    AssetHandle handle = GenerateAssetHandle();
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

AssetHandle AssetManager::GetPixelShader(const std::wstring& path)
{
    // Tương tự Vertex Shader (Ông tự copy logic cache vào nếu muốn, hoặc dùng chung map cache)
    auto shader = CreateScope<PixelShader>(s_direct3D, path);
    AssetHandle handle = GenerateAssetHandle();
    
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
AssetHandle AssetManager::CreateMaterial(AssetHandle vsHandle, AssetHandle psHandle)
{
    auto material = CreateScope<Material>(vsHandle, psHandle);
    AssetHandle handle = GenerateAssetHandle();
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
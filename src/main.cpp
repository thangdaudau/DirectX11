#include "Application.h"

// Editor::Scene & Data
#include "editor/SceneNode.h"
#include "editor/Components.h"

//
#include "math/Transform.h"

// Resources
#include "memory/AssetManager.h"
#include "resource/VertexType.h"


using namespace Core;
using namespace DirectX;

// --- DỮ LIỆU MẪU (CUBE) ---
VertexType::VertexPosNormUV g_CubeVertices[] =
{
    // ===== Front Face (Z = -1) =====
    { { -1, -1, -1 }, {  0,  0, -1 }, { 0, 1 } },
    { { -1,  1, -1 }, {  0,  0, -1 }, { 0, 0 } },
    { {  1,  1, -1 }, {  0,  0, -1 }, { 1, 0 } },
    { {  1, -1, -1 }, {  0,  0, -1 }, { 1, 1 } },

    // ===== Back Face (Z = +1) =====
    { { -1, -1,  1 }, {  0,  0,  1 }, { 0, 1 } },
    { {  1, -1,  1 }, {  0,  0,  1 }, { 1, 1 } },
    { {  1,  1,  1 }, {  0,  0,  1 }, { 1, 0 } },
    { { -1,  1,  1 }, {  0,  0,  1 }, { 0, 0 } },

    // ===== Top Face (Y = +1) =====
    { { -1,  1, -1 }, {  0,  1,  0 }, { 0, 1 } },
    { { -1,  1,  1 }, {  0,  1,  0 }, { 0, 0 } },
    { {  1,  1,  1 }, {  0,  1,  0 }, { 1, 0 } },
    { {  1,  1, -1 }, {  0,  1,  0 }, { 1, 1 } },

    // ===== Bottom Face (Y = -1) =====
    { { -1, -1, -1 }, {  0, -1,  0 }, { 0, 1 } },
    { {  1, -1, -1 }, {  0, -1,  0 }, { 1, 1 } },
    { {  1, -1,  1 }, {  0, -1,  0 }, { 1, 0 } },
    { { -1, -1,  1 }, {  0, -1,  0 }, { 0, 0 } },

    // ===== Left Face (X = -1) =====
    { { -1, -1,  1 }, { -1,  0,  0 }, { 0, 1 } },
    { { -1,  1,  1 }, { -1,  0,  0 }, { 0, 0 } },
    { { -1,  1, -1 }, { -1,  0,  0 }, { 1, 0 } },
    { { -1, -1, -1 }, { -1,  0,  0 }, { 1, 1 } },

    // ===== Right Face (X = +1) =====
    { {  1, -1, -1 }, {  1,  0,  0 }, { 0, 1 } },
    { {  1,  1, -1 }, {  1,  0,  0 }, { 0, 0 } },
    { {  1,  1,  1 }, {  1,  0,  0 }, { 1, 0 } },
    { {  1, -1,  1 }, {  1,  0,  0 }, { 1, 1 } },
};


uint32_t g_CubeIndices[] = {
    0, 1, 2, 0, 2, 3,       // Front
    4, 5, 6, 4, 6, 7,       // Back
    8, 9, 10, 8, 10, 11,    // Top
    12, 13, 14, 12, 14, 15, // Bottom
    16, 17, 18, 16, 18, 19, // Left
    20, 21, 22, 20, 22, 23  // Right
};

class Sandbox : public Application
{
public:
    Sandbox() : Application("My DirectX11 Editor")
    {
        // 1. Khởi tạo dữ liệu Editor::Scene (Load Resources, tạo Node)
        InitEditorScene();

        // 2. Gắn Editor Layer vào để nó quản lý việc vẽ và điều khiển Camera
        PushLayer(CreateScope<Editor::EditorLayer>());
    }

    ~Sandbox() = default;

    void InitEditorScene()
    {
        [[maybe_unused]] Editor::Scene* editorScene = GetEditorScene();
        if (!editorScene) return;

        // --- BƯỚC 1: LOAD ASSETS ---
        [[maybe_unused]] AssetHandle vsHandle = AssetManager::GetVertexShader(L"../../assets/Shaders/PhongVS.hlsl");
        [[maybe_unused]] AssetHandle psHandle = AssetManager::GetPixelShader(L"../../assets/Shaders/PhongPS.hlsl");
        [[maybe_unused]] AssetHandle lightPsHandle = AssetManager::GetPixelShader(L"../../assets/Shaders/Unlit.hlsl");
        
        // Tạo Material từ Pipeline
        [[maybe_unused]] AssetHandle cubeMatHandle = AssetManager::CreateMaterial(vsHandle, psHandle);
        [[maybe_unused]] AssetHandle lightMatHandle = AssetManager::CreateMaterial(vsHandle, lightPsHandle);        


        // Tạo Mesh từ dữ liệu thô (Cube)
        [[maybe_unused]] AssetHandle cubeMeshHandle = AssetManager::CreateMesh(
            "CubeMesh",
            g_CubeVertices, sizeof(g_CubeVertices),
            g_CubeIndices, sizeof(g_CubeIndices),
            sizeof(g_CubeVertices[0])
        );
    }

    // Application yêu cầu implement OnUpdate, nhưng Editor::EditorLayer đã lo hết rồi
    void OnUpdate(float dt) override 
    {
        // Có thể thêm logic toàn cục ở đây (VD: FPS Counter log)
    }

private:
};

// --- ENTRY POINT ---
Core::Application* Core::CreateApplication()
{
    return new Sandbox();
}
int main()
{
    auto App = Scope<Core::Application>(Core::CreateApplication());
    App->Run();
    return 0;
}
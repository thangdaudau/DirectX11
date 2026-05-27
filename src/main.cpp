#include "base/Application.h"

// Scene & Data
#include "scene/Components.h"
#include "scene/Entity.h"

// editor
#include "editor/EditorLayer.h"

// Resources
#include "memory/AssetManager.h"
#include "resource/VertexType.h"



using namespace Core;
using namespace DirectX;

VertexType::VertexPosNormUV g_CubeVertices[] =
{
    // ===== Front Face (Z = -0.5) =====
    { { -0.5f, -0.5f, -0.5f }, {  0,  0, -1 }, { 0, 1 } },
    { { -0.5f,  0.5f, -0.5f }, {  0,  0, -1 }, { 0, 0 } },
    { {  0.5f,  0.5f, -0.5f }, {  0,  0, -1 }, { 1, 0 } },
    { {  0.5f, -0.5f, -0.5f }, {  0,  0, -1 }, { 1, 1 } },

    // ===== Back Face (Z = +0.5) =====
    { { -0.5f, -0.5f,  0.5f }, {  0,  0,  1 }, { 0, 1 } },
    { {  0.5f, -0.5f,  0.5f }, {  0,  0,  1 }, { 1, 1 } },
    { {  0.5f,  0.5f,  0.5f }, {  0,  0,  1 }, { 1, 0 } },
    { { -0.5f,  0.5f,  0.5f }, {  0,  0,  1 }, { 0, 0 } },

    // ===== Top Face (Y = +0.5) =====
    { { -0.5f,  0.5f, -0.5f }, {  0,  1,  0 }, { 0, 1 } },
    { { -0.5f,  0.5f,  0.5f }, {  0,  1,  0 }, { 0, 0 } },
    { {  0.5f,  0.5f,  0.5f }, {  0,  1,  0 }, { 1, 0 } },
    { {  0.5f,  0.5f, -0.5f }, {  0,  1,  0 }, { 1, 1 } },

    // ===== Bottom Face (Y = -0.5) =====
    { { -0.5f, -0.5f, -0.5f }, {  0, -1,  0 }, { 0, 1 } },
    { {  0.5f, -0.5f, -0.5f }, {  0, -1,  0 }, { 1, 1 } },
    { {  0.5f, -0.5f,  0.5f }, {  0, -1,  0 }, { 1, 0 } },
    { { -0.5f, -0.5f,  0.5f }, {  0, -1,  0 }, { 0, 0 } },

    // ===== Left Face (X = -0.5) =====
    { { -0.5f, -0.5f,  0.5f }, { -1,  0,  0 }, { 0, 1 } },
    { { -0.5f,  0.5f,  0.5f }, { -1,  0,  0 }, { 0, 0 } },
    { { -0.5f,  0.5f, -0.5f }, { -1,  0,  0 }, { 1, 0 } },
    { { -0.5f, -0.5f, -0.5f }, { -1,  0,  0 }, { 1, 1 } },

    // ===== Right Face (X = +0.5) =====
    { {  0.5f, -0.5f, -0.5f }, {  1,  0,  0 }, { 0, 1 } },
    { {  0.5f,  0.5f, -0.5f }, {  1,  0,  0 }, { 0, 0 } },
    { {  0.5f,  0.5f,  0.5f }, {  1,  0,  0 }, { 1, 0 } },
    { {  0.5f, -0.5f,  0.5f }, {  1,  0,  0 }, { 1, 1 } },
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
        InitEditorScene();
        PushLayer(CreateScope<EditorLayer>());
    }

    ~Sandbox() = default;

    void InitEditorScene()
    {
        [[maybe_unused]] Scene* scene = GetScene();
        if (!scene) return;

        Entity box = scene->CreateEntity("box");
        auto& boxMesh = box.AddComponent<MeshRendererComponent>();
        boxMesh.MeshHandle = AssetManager::CreateMesh(
            "cube",
            g_CubeVertices, sizeof(g_CubeVertices),
            g_CubeIndices, sizeof(g_CubeIndices),
            sizeof(g_CubeVertices[0])
        );
        boxMesh.MaterialHandle = AssetManager::CreateMaterial(
            AssetManager::GetVertexShader(CORE_SOURCE_DIR"/assets/Shaders/PhongVS.hlsl"),
            AssetManager::GetPixelShader(CORE_SOURCE_DIR"/assets/Shaders/PhongPS.hlsl")
        );

        Entity sun = scene->CreateEntity("sun");
        auto& lightComp = sun.AddComponent<LightComponent>();
        lightComp.Data.Type = LightType::Directional;
    }

    void OnUpdate(float dt) override {}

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
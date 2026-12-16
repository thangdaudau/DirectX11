#include "Application.h"

// Scene & Data
#include "scene/Components.h"
#include "scene/Entity.h"

// editor
#include "editor/EditorLayer.h"

// Resources
#include "asset/AssetManager.h"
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
        PushLayer(std::make_unique<EditorLayer>());
    }

    ~Sandbox() = default;

    void InitEditorScene()
    {
        [[maybe_unused]] Scene* scene = GetScene();
        if (!scene) return;

        [[maybe_unused]] AssetHandle unitBoxMesh = AssetManager::CreateMesh(
            "plane",
            g_CubeVertices, sizeof(g_CubeVertices),
            g_CubeIndices, sizeof(g_CubeIndices),
            sizeof(g_CubeVertices[0])
        );
        [[maybe_unused]] AssetHandle material = AssetManager::CreateMaterial(
            AssetManager::GetVertexShader(CORE_SOURCE_DIR"/assets/Shaders/PhongVS.hlsl"),
            AssetManager::GetPixelShader(CORE_SOURCE_DIR"/assets/Shaders/PhongPS.hlsl")
        );

        Entity plane = scene->CreateEntity("plane");
        auto& planeMesh = plane.AddComponent<MeshRendererComponent>();
        planeMesh.MeshHandle = unitBoxMesh;
        planeMesh.MaterialHandle = material;
        auto& planeTransform = plane.GetComponent<TransformComponent>();
        planeTransform.Scale = { 10.0f, 0.1f, 10.0f };
        planeTransform.Position.y -= planeTransform.Scale.y * 0.5f;

        Entity box = scene->CreateEntity("box");
        auto& boxMesh = box.AddComponent<MeshRendererComponent>();
        boxMesh.MeshHandle = unitBoxMesh;
        boxMesh.MaterialHandle = material;
        auto& boxTransform = box.GetComponent<TransformComponent>();
        boxTransform.Position.y += boxTransform.Scale.y * 0.5f;

        Entity pointlight = scene->CreateEntity("pointlight");
        auto& lightComp = pointlight.AddComponent<LightComponent>();
        lightComp.Data.Type = LightType::Point;
        auto& lightTransform = pointlight.GetComponent<TransformComponent>();
        lightTransform.Position.y = 2;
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
    auto App = std::unique_ptr<Core::Application>(Core::CreateApplication());
    App->Run();
    return 0;
}
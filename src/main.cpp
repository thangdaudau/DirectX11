#include "Application.h"

// Editor::Scene & Data
#include "editor/SceneNode.h"
#include "editor/MeshComponent.h"
#include "editor/LightComponent.h"
#include "editor/RigidBodyComponent.h"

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

        GetEditorScene()->OnRuntimeStart();
    }

    ~Sandbox() = default;

    void InitEditorScene()
    {
        Editor::Scene* editorScene = GetEditorScene();
        if (!editorScene) return;

        // --- BƯỚC 1: LOAD ASSETS ---
        AssetHandle vsHandle = AssetManager::GetVertexShader(L"../../assets/Shaders/PhongVS.hlsl");
        AssetHandle psHandle = AssetManager::GetPixelShader(L"../../assets/Shaders/PhongPS.hlsl");
        AssetHandle lightPsHandle = AssetManager::GetPixelShader(L"../../assets/Shaders/Unlit.hlsl");
        
        // Tạo Material từ Pipeline
        AssetHandle cubeMatHandle = AssetManager::CreateMaterial(vsHandle, psHandle);
        AssetHandle lightMatHandle = AssetManager::CreateMaterial(vsHandle, lightPsHandle);        


        // Tạo Mesh từ dữ liệu thô (Cube)
        AssetHandle cubeMeshHandle = AssetManager::CreateMesh(
            "CubeMesh",
            g_CubeVertices, sizeof(g_CubeVertices),
            g_CubeIndices, sizeof(g_CubeIndices),
            sizeof(g_CubeVertices[0])
        );
        

        // --- BƯỚC 2: BUILD SCENE GRAPH ---
        {
            auto groundNode = CreateScope<Editor::SceneNode>("Ground");
            groundNode->Transform.Scale = { 30, 0.2f, 30 };
            groundNode->Transform.Position = { 0, -0.2f, 0 };
            // groundNode->Transform.SetRotationFromEuler(-0.5f, 0.0f, -0.0f);

            auto meshComp = groundNode->AddComponent<Editor::MeshComponent>();
            meshComp->MeshHandle = cubeMeshHandle;
            meshComp->MaterialHandle = cubeMatHandle;

            auto rb = groundNode->AddComponent<Editor::RigidBodyComponent>();
            rb->Type = Physics::BodyType::Static;
            rb->Shape = CreateRef<Physics::BoxShape>(DirectX::XMFLOAT3{
                groundNode->Transform.Scale.x,
                groundNode->Transform.Scale.y,
                groundNode->Transform.Scale.z
            });
            rb->Friction = 0.5f;
            rb->Restitution = 1.0f;
            editorScene->GetRoot()->AddChild(std::move(groundNode));
        }
        // {
        //     auto cubeNode = CreateScope<Editor::SceneNode>("Cube0");
        //     cubeNode->Transform.Position = { 0, 7, 0 };
        //     cubeNode->Transform.SetRotationFromEuler(XM_PIDIV4, XM_PIDIV4, XM_PIDIV4);

        //     auto meshComp = cubeNode->AddComponent<Editor::MeshComponent>();
        //     meshComp->MeshHandle = cubeMeshHandle;
        //     meshComp->MaterialHandle = cubeMatHandle;

        //     auto rb = cubeNode->AddComponent<Editor::RigidBodyComponent>();
        //     rb->Type = Physics::BodyType::Dynamic;
        //     rb->Shape = CreateRef<Physics::BoxShape>(DirectX::XMFLOAT3{ 1, 1, 1 });
        //     rb->Mass = 1.0f;

        //     rb->Friction = 0.5f;
        //     rb->Restitution = 0.5f; // Nảy nảy
        //     editorScene->GetRoot()->AddChild(std::move(cubeNode));
        // }
        {
            auto cubeNode = CreateScope<Editor::SceneNode>("Cube0");
            cubeNode->Transform.Position = { 0.0f, 1.6f, 0 };
            cubeNode->Transform.SetRotationFromEuler(0.78f, 0.0f, -0.78f);

            auto meshComp = cubeNode->AddComponent<Editor::MeshComponent>();
            meshComp->MeshHandle = cubeMeshHandle;
            meshComp->MaterialHandle = cubeMatHandle;

            auto rb = cubeNode->AddComponent<Editor::RigidBodyComponent>();
            rb->Type = Physics::BodyType::Dynamic;
            rb->Shape = CreateRef<Physics::BoxShape>(DirectX::XMFLOAT3{ 1, 1, 1 });
            rb->Mass = 1.0f;

            rb->Friction = 0.5f;
            rb->Restitution = 0.6f; // Nảy nảy
            editorScene->GetRoot()->AddChild(std::move(cubeNode));
        }
        // {
        //     auto cubeNode = CreateScope<Editor::SceneNode>("Cube0");
        //     cubeNode->Transform.Position = { 0, 1, 0 };
        //     // cubeNode->Transform.SetRotationFromEuler(-0.4f, 0.4f, -0.4f);

        //     auto meshComp = cubeNode->AddComponent<Editor::MeshComponent>();
        //     meshComp->MeshHandle = cubeMeshHandle;
        //     meshComp->MaterialHandle = cubeMatHandle;

        //     auto rb = cubeNode->AddComponent<Editor::RigidBodyComponent>();
        //     rb->Type = Physics::BodyType::Dynamic;
        //     rb->Shape = CreateRef<Physics::BoxShape>(DirectX::XMFLOAT3{ 1, 1, 1 });
        //     rb->Mass = 1.0f;

        //     rb->Friction = 0.5f;
        //     rb->Restitution = 0.3f; // Nảy nảy
        //     editorScene->GetRoot()->AddChild(std::move(cubeNode));
        // }

        
        {
        {
            auto lightNode = CreateScope<Editor::SceneNode>("Sun");

            Core::LightData lightData;
            lightData.Direction = { 1.0f, -1.0f, -1.0f };
            lightData.Intensity = 0.5f;
            auto lightComp = lightNode->AddComponent<Editor::LightComponent>();
            lightComp->SetLightData(lightData);

            editorScene->GetRoot()->AddChild(std::move(lightNode));
        }
        {
            auto lightNode = CreateScope<Editor::SceneNode>("Spot");
            lightNode->Transform.Position = { 0.0f, 4.0f, -3.0f };
            lightNode->Transform.Scale = { 0.05f, 0.05f, 0.05f };

            Core::LightData lightData;
            lightData.Direction = { 0.0f, -4.0f, 4.0f };
            lightData.Type = LightType::Spot;
            lightData.Range = 14.0f;
            auto lightComp = lightNode->AddComponent<Editor::LightComponent>();
            lightComp->SetLightData(lightData);

            auto lightMeshComp = lightNode->AddComponent<Editor::MeshComponent>();
            lightMeshComp->MeshHandle = cubeMeshHandle;
            lightMeshComp->MaterialHandle = lightMatHandle;

            editorScene->GetRoot()->AddChild(std::move(lightNode));
        }
        

        { // +Y
            // Light +X
            {
                auto lightNode = CreateScope<Editor::SceneNode>("Light_PosX");
                lightNode->Transform.Position = { 25.0f, 15.0f, 0.0f };
                lightNode->Transform.Scale = {0.2f, 0.2f, 0.2f};
    
                Core::LightData lightData;
                lightData.Type = LightType::Point;
                lightData.Intensity = 1.5f;
                lightData.Range = 65.0f;
                auto lightComp = lightNode->AddComponent<Editor::LightComponent>();
                lightComp->SetLightData(lightData);

                auto lightMeshComp = lightNode->AddComponent<Editor::MeshComponent>();
                lightMeshComp->MeshHandle = cubeMeshHandle;
                lightMeshComp->MaterialHandle = lightMatHandle;

                editorScene->GetRoot()->AddChild(std::move(lightNode));
            }
    
            // Light -X
            {
                auto lightNode = CreateScope<Editor::SceneNode>("Light_NegX");
                lightNode->Transform.Position = { -25.0f, 15.0f, 0.0f };
                lightNode->Transform.Scale = {0.2f, 0.2f, 0.2f};
    
                Core::LightData lightData;
                lightData.Type = LightType::Point;
                lightData.Intensity = 1.5f;
                lightData.Range = 65.0f;    
                auto lightComp = lightNode->AddComponent<Editor::LightComponent>();
                lightComp->SetLightData(lightData);

                auto lightMeshComp = lightNode->AddComponent<Editor::MeshComponent>();
                lightMeshComp->MeshHandle = cubeMeshHandle;
                lightMeshComp->MaterialHandle = lightMatHandle;

                editorScene->GetRoot()->AddChild(std::move(lightNode));
            }
    
            // Light +Z
            {
                auto lightNode = CreateScope<Editor::SceneNode>("Light_PosZ");
                lightNode->Transform.Position = { 0.0f, 15.0f, 25.0f };
                lightNode->Transform.Scale = {0.2f, 0.2f, 0.2f};
    
                Core::LightData lightData;
                lightData.Type = LightType::Point;
                lightData.Intensity = 1.5f;
                lightData.Range = 65.0f;   
                auto lightComp = lightNode->AddComponent<Editor::LightComponent>();
                lightComp->SetLightData(lightData);

                auto lightMeshComp = lightNode->AddComponent<Editor::MeshComponent>();
                lightMeshComp->MeshHandle = cubeMeshHandle;
                lightMeshComp->MaterialHandle = lightMatHandle;
                
                editorScene->GetRoot()->AddChild(std::move(lightNode));
            }
    
            // Light -Z
            {
                auto lightNode = CreateScope<Editor::SceneNode>("Light_NegZ");
                lightNode->Transform.Position = { 0.0f, 15.0f, -25.0f };
                lightNode->Transform.Scale = {0.2f, 0.2f, 0.2f};
    
                Core::LightData lightData;
                lightData.Type = LightType::Point;
                lightData.Intensity = 1.5f;
                lightData.Range = 65.0f;    
                auto lightComp = lightNode->AddComponent<Editor::LightComponent>();
                lightComp->SetLightData(lightData);

                auto lightMeshComp = lightNode->AddComponent<Editor::MeshComponent>();
                lightMeshComp->MeshHandle = cubeMeshHandle;
                lightMeshComp->MaterialHandle = lightMatHandle;
                
                editorScene->GetRoot()->AddChild(std::move(lightNode));
            }
        }

        { // -Y
            // Light +X
            {
                auto lightNode = CreateScope<Editor::SceneNode>("Light_PosX");
                lightNode->Transform.Position = { 25.0f, -15.0f, 0.0f };
                lightNode->Transform.Scale = {0.2f, 0.2f, 0.2f};
    
                Core::LightData lightData;
                lightData.Type = LightType::Point;
                lightData.Intensity = 1.0f;
                lightData.Range = 65.0f;
                auto lightComp = lightNode->AddComponent<Editor::LightComponent>();
                lightComp->SetLightData(lightData);

                auto lightMeshComp = lightNode->AddComponent<Editor::MeshComponent>();
                lightMeshComp->MeshHandle = cubeMeshHandle;
                lightMeshComp->MaterialHandle = lightMatHandle;

                editorScene->GetRoot()->AddChild(std::move(lightNode));
            }
    
            // Light -X
            {
                auto lightNode = CreateScope<Editor::SceneNode>("Light_NegX");
                lightNode->Transform.Position = { -25.0f, -15.0f, 0.0f };
                lightNode->Transform.Scale = {0.2f, 0.2f, 0.2f};
    
                Core::LightData lightData;
                lightData.Type = LightType::Point;
                lightData.Intensity = 1.0f;
                lightData.Range = 65.0f;    
                auto lightComp = lightNode->AddComponent<Editor::LightComponent>();
                lightComp->SetLightData(lightData);

                auto lightMeshComp = lightNode->AddComponent<Editor::MeshComponent>();
                lightMeshComp->MeshHandle = cubeMeshHandle;
                lightMeshComp->MaterialHandle = lightMatHandle;

                editorScene->GetRoot()->AddChild(std::move(lightNode));
            }
    
            // Light +Z
            {
                auto lightNode = CreateScope<Editor::SceneNode>("Light_PosZ");
                lightNode->Transform.Position = { 0.0f, -15.0f, 25.0f };
                lightNode->Transform.Scale = {0.2f, 0.2f, 0.2f};
    
                Core::LightData lightData;
                lightData.Type = LightType::Point;
                lightData.Intensity = 1.0f;
                lightData.Range = 65.0f;    
                auto lightComp = lightNode->AddComponent<Editor::LightComponent>();
                lightComp->SetLightData(lightData);

                auto lightMeshComp = lightNode->AddComponent<Editor::MeshComponent>();
                lightMeshComp->MeshHandle = cubeMeshHandle;
                lightMeshComp->MaterialHandle = lightMatHandle;
                
                editorScene->GetRoot()->AddChild(std::move(lightNode));
            }
    
            // Light -Z
            {
                auto lightNode = CreateScope<Editor::SceneNode>("Light_NegZ");
                lightNode->Transform.Position = { 0.0f, -15.0f, -25.0f };
                lightNode->Transform.Scale = {0.2f, 0.2f, 0.2f};
    
                Core::LightData lightData;
                lightData.Type = LightType::Point;
                lightData.Intensity = 1.0f;
                lightData.Range = 65.0f;    
                auto lightComp = lightNode->AddComponent<Editor::LightComponent>();
                lightComp->SetLightData(lightData);

                auto lightMeshComp = lightNode->AddComponent<Editor::MeshComponent>();
                lightMeshComp->MeshHandle = cubeMeshHandle;
                lightMeshComp->MaterialHandle = lightMatHandle;
                
                editorScene->GetRoot()->AddChild(std::move(lightNode));
            }
        }
        }
    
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
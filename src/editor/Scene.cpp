#include "Scene.h"

namespace Core::Editor
{

Scene::Scene()
{
    m_root = CreateScope<SceneNode>("Root");
}

void Scene::OnUpdate(float dt)
{
    m_root->UpdateWorldTransform(DirectX::XMMatrixIdentity());
}

void Scene::OnRuntimeStart()
{
    m_isRunning = true;
    
    // 1. Setup Physics World
    Physics::PhysicsSetting settings;
    m_physicsSystem = CreateScope<Physics::PhysicsSystem>(settings);
    m_physicsSystem->Init();
    m_physicsSystem->OnRuntimeStart();

    // 2. Tạo Body từ dữ liệu SceneNode
    TraverseScene([this](SceneNode* node) {
        auto* rbComp = node->GetComponent<RigidBodyComponent>();
        
        if (rbComp) 
        {
            Physics::RigidBodySpec spec;
            
            // DIRECT ACCESS: Lấy dữ liệu từ SceneNode::Transform
            spec.InitialPosition = node->Transform.Position;
            spec.InitialRotation = node->Transform.QuaternionRotation;
            spec.Type            = rbComp->Type;
            spec.Shape           = rbComp->Shape.get();
            spec.Mass            = rbComp->Mass;
            spec.StaticFriction  = rbComp->StaticFriction;
            spec.DynamicFriction = rbComp->DynamicFriction;
            spec.Restitution     = rbComp->Restitution;

            // Tạo body và link handle
            rbComp->RuntimeBodyDynamic = m_physicsSystem->CreateRigidBody(spec);
        }
    });
}

void Scene::OnUpdateRuntime(float dt)
{
    if (!m_physicsSystem) return;

    // 1. Tính toán vật lý
    m_physicsSystem->Step(dt);
    
    // 2. Sync ngược từ Physics về SceneNode
    TraverseScene([](SceneNode* node) {
        auto* rbComp = node->GetComponent<RigidBodyComponent>();
        
        if (rbComp && rbComp->RuntimeBodyDynamic)
        {
            Physics::RigidBodyDynamic* body = rbComp->RuntimeBodyDynamic;

            // DIRECT ACCESS: Ghi đè vào SceneNode::Transform
            node->Transform.Position = body->GetPosition();
            node->Transform.QuaternionRotation = body->GetRotation();
        }
    });
    
    // 3. Update lại Ma trận World cho toàn bộ cây Scene
    if (m_root)
        m_root->UpdateWorldTransform(DirectX::XMMatrixIdentity());
}

void Scene::OnRuntimeStop()
{
    m_isRunning = false;

    // Clear pointer để tránh crash
    TraverseScene([](SceneNode* node) {
        if (auto* rbComp = node->GetComponent<RigidBodyComponent>())
        {
            rbComp->RuntimeBodyDynamic = nullptr;
        }
    });

    m_physicsSystem->OnRuntimeStop();
    m_physicsSystem->Cleanup();
    m_physicsSystem = nullptr;
}

std::vector<Core::LightData> Scene::CollectLights() const
{
    std::vector<Core::LightData> ret;
    TraverseScene([&](SceneNode* node) {
        if (auto* light = node->GetComponent<LightComponent>())
        {
            Core::LightData lightData;
            lightData.Position      = light->Position;
            lightData.Range         = light->Range;
            lightData.Direction     = light->Direction;
            lightData.Intensity     = light->Intensity;
            lightData.Color         = light->Color;
            lightData.Type          = static_cast<uint32_t>(light->Type);
            lightData.CutOff        = light->CutOff;
            lightData.OuterCutOff   = light->OuterCutOff;
            lightData.IsDefaultAttenuation = light->IsDefaultAttenuation;
            lightData.Constant      = light->Constant;
            lightData.Linear        = light->Linear;
            lightData.Quadratic     = light->Quadratic;

            DirectX::XMMATRIX worldMatrix= node->GetWorldMatrix();

            // Position (Point / Spot)
            if (light->Type != LightType::Directional)
            {
                DirectX::XMVECTOR pos = DirectX::XMVector3TransformCoord(
                    DirectX::XMLoadFloat3(&lightData.Position), worldMatrix);
                DirectX::XMStoreFloat3(&lightData.Position, pos);
            }

            // Direction (Directional / Spot)
            if (light->Type != LightType::Point)
            {
                DirectX::XMVECTOR dir = DirectX::XMVector3TransformNormal(
                    DirectX::XMLoadFloat3(&lightData.Direction), worldMatrix);
                dir = DirectX::XMVector3Normalize(dir);
                DirectX::XMStoreFloat3(&lightData.Direction, dir);
            }
            ret.push_back(lightData);
        }
    });
    return ret;
}

} // namespace Core::Editor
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
    Physics::PhysicsSettings settings;
    m_physicsSystem = CreateScope<Physics::PhysicsSystem>(settings);
    m_physicsSystem->OnRuntimeStart();

    // 2. Tạo Body từ dữ liệu SceneNode
    TraverseScene([this](SceneNode* node) {
        auto* rbComp = node->GetComponent<RigidBodyComponent>();
        
        if (rbComp) 
        {
            Physics::RigidBodySpecification spec = rbComp->ToSpecification();
            
            // DIRECT ACCESS: Lấy dữ liệu từ SceneNode::Transform
            spec.InitialPosition = node->Transform.Position;
            spec.InitialRotation = node->Transform.QuaternionRotation;

            // Tạo body và link handle
            rbComp->RuntimeBody = m_physicsSystem->CreateBody(spec);
        }
    });
}

void Scene::OnUpdateRuntime(float dt)
{
    if (!m_physicsSystem) return;

    // 1. Tính toán vật lý
    m_physicsSystem->Simulate(dt);

#ifdef DEBUG

    DebugPoints.clear();
    DebugLines.clear();
    auto debugData = m_physicsSystem->GetContactDebugData();
    for (auto [pos, velA, velB] : debugData)
    {
        VertexType::VertexPosColor a, b;

        a.Position = pos;
        a.Color = { 1.0f, 0.0f, 0.0f, 1.0f };
        DebugPoints.push_back(a);

        b.Position = { pos.x + velA.x, pos.y + velA.y, pos.z + velA.z };
        b.Color = { 0.0f, 1.0f, 0.0f, 1.0f };
        DebugLines.push_back(a);
        DebugLines.push_back(b);

        b.Position = { pos.x + velB.x, pos.y + velB.y, pos.z + velB.z };
        b.Color = { 0.0f, 0.0f, 1.0f, 1.0f };
        DebugLines.push_back(a);
        DebugLines.push_back(b);
    };

    auto debugData1 = m_physicsSystem->GetVelocityDebugData();
    for (auto [pos, li, ang] : debugData1)
    {
        VertexType::VertexPosColor a, b;
        a.Position = pos;
        a.Color = { 0.0f, 1.0f, 0.0f, 1.0f };

        b.Position = { pos.x + li.x, pos.y + li.y, pos.z + li.z };
        b.Color = { 0.0f, 1.0f, 0.0f, 1.0f };
        DebugLines.push_back(a);
        DebugLines.push_back(b);

        b.Position = { pos.x + ang.x, pos.y + ang.y, pos.z + ang.z };
        a.Color = { 0.0f, 0.0f, 1.0f, 1.0f };
        DebugLines.push_back(a);
        DebugLines.push_back(b);
    }
    
#endif
    
    // 2. Sync ngược từ Physics về SceneNode
    TraverseScene([](SceneNode* node) {
        auto* rbComp = node->GetComponent<RigidBodyComponent>();
        
        if (rbComp && rbComp->RuntimeBody)
        {
            Physics::RigidBody* body = rbComp->RuntimeBody;

            // DIRECT ACCESS: Ghi đè vào SceneNode::Transform
            DirectX::XMStoreFloat3(&node->Transform.Position, body->GetPosition());
            DirectX::XMStoreFloat4(&node->Transform.QuaternionRotation, body->GetRotation());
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
            rbComp->RuntimeBody = nullptr;
        }
    });

    m_physicsSystem->OnRuntimeStop();
    m_physicsSystem = nullptr;
}

std::vector<Core::LightData> Scene::CollectLights() const
{
    std::vector<Core::LightData> ret;
    TraverseScene([&](SceneNode* node) {
        if (auto* light = node->GetComponent<LightComponent>())
            ret.push_back(light->BuildRenderLight(node->GetWorldMatrix()));
    });
    return ret;
}

} // namespace Core::Editor
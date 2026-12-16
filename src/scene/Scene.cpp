#include "Scene.h"
#include "Entity.h"
#include "math/Transform.h"
#include "Components.h"

namespace Core
{

Scene::Scene()
{
}

void Scene::OnUpdate(float dt)
{
    auto view = m_registry.view<TransformComponent>();
    view.each([](TransformComponent& transformComp) {
        // TODO: Hierachies
        transformComp.WorldMatrixCache = Math::ComputeWorldMatrix(transformComp.Position, transformComp.QuaternionRotation, transformComp.Scale);
    });
}

void Scene::OnRuntimeStart()
{
    m_isRunning = true;
    
    // Setup Physics World
    Physics::PhysicsSetting settings;
    m_physicsSystem = std::make_unique<Physics::PhysicsSystem>(settings);
    m_physicsSystem->OnRuntimeStart();

    // Tạo Body từ dữ liệu SceneNode
    auto view = m_registry.view<RigidBodyComponent, const TransformComponent>();
    view.each([this](RigidBodyComponent& rbComp, const TransformComponent& transformComp) {
        Physics::RigidBodySpec spec;
            
        spec.InitialPosition = transformComp.Position;
        spec.InitialRotation = transformComp.QuaternionRotation;
        spec.Type            = rbComp.Type;
        spec.Shape           = rbComp.Shape.get();
        spec.Mass            = rbComp.Mass;
        spec.StaticFriction  = rbComp.StaticFriction;
        spec.DynamicFriction = rbComp.DynamicFriction;
        spec.Restitution     = rbComp.Restitution;

        // Tạo body và link handle
        rbComp.RuntimeBody = m_physicsSystem->CreateRigidBody(spec);
    });
}

void Scene::OnUpdateRuntime(float dt)
{
    if (!m_physicsSystem) return;

    m_physicsSystem->Step(dt);
    // m_physicsSystem->Poll(); // Để sau
    
    // Sync ngược từ Physics về SceneNode
    auto view = m_registry.view<const RigidBodyComponent, TransformComponent>();
    view.each([](const RigidBodyComponent& rbComp, TransformComponent& transformComp) {
        if (rbComp.Type == Physics::RigidBodyType::Static) return;
        Physics::RigidBody* body = rbComp.RuntimeBody;

        transformComp.Position = body->GetPosition();
        transformComp.QuaternionRotation = body->GetRotation();

        // TODO: Hierachies
        transformComp.WorldMatrixCache = Math::ComputeWorldMatrix(transformComp.Position, transformComp.QuaternionRotation, transformComp.Scale);
    });
}

void Scene::OnRuntimeStop()
{
    m_isRunning = false;

    // Clear pointer để tránh crash
    auto view = m_registry.view<RigidBodyComponent>();
    view.each([](RigidBodyComponent& rbComp) {
        rbComp.RuntimeBody = nullptr;
    });

    m_physicsSystem->OnRuntimeStop();
    m_physicsSystem = nullptr;
}

std::vector<Core::LightData> Scene::CollectLights() const
{
    std::vector<Core::LightData> ret;

    auto view = m_registry.view<const LightComponent, const TransformComponent>();
    view.each([&ret](const LightComponent& lightComp, const TransformComponent& transformComp) {
        Core::LightData lightData = lightComp.Data;

        DirectX::XMMATRIX worldMatrix = transformComp.WorldMatrixCache;

        // Position (Point / Spot)
        if (lightData.Type != LightType::Directional)
        {
            DirectX::XMVECTOR pos = DirectX::XMVector3TransformCoord(
                DirectX::XMLoadFloat3(&lightData.Position), worldMatrix);
            DirectX::XMStoreFloat3(&lightData.Position, pos);
        }

        // Direction (Directional / Spot)
        if (lightData.Type != LightType::Point)
        {
            DirectX::XMVECTOR dir = DirectX::XMVector3TransformNormal(
                DirectX::XMLoadFloat3(&lightData.Direction), worldMatrix);
            dir = DirectX::XMVector3Normalize(dir);
            DirectX::XMStoreFloat3(&lightData.Direction, dir);
        }
        ret.push_back(lightData);
    });

    return ret;
}

Entity Scene::CreateEntity(const std::string& name)
{
    return CreateEntityWithUUID(UUID(), name);
}

Entity Scene::CreateEntityWithUUID(UUID uuid, const std::string& name)
{
    entt::entity entityHandle = m_registry.create();
    Entity entity(this, entityHandle);

    [[maybe_unused]] auto idComp = entity.AddComponent<IDComponent>(uuid);
    [[maybe_unused]] auto transformComp = entity.AddComponent<TransformComponent>();
    entity.AddComponent<TagComponent>().Name = name;

    m_entityMap[uuid] = entityHandle;

    return entity;
}

Entity Scene::GetEntity(entt::entity entityHandle)
{
    CORE_ASSERT(m_registry.valid(entityHandle));
    return Entity(this, entityHandle);
}

Entity Scene::GetEntity(UUID id)
{
    auto it = m_entityMap.find(id);
    CORE_ASSERT(it != m_entityMap.end());
    return Entity(this, it->second);
}
} // namespace Core::Editor
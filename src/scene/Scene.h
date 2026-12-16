#pragma once

#include "Components.h"
#include "physics/PhysicsSystem.h"
#include "render/Light.h"

namespace Core
{

class Entity;

class Scene
{
public:
    Scene();
    ~Scene() = default;

    void OnUpdate(float dt); // Update Editor (dùng gizmo, cam editor)
    
    // --- Runtime Lifecycle ---
    bool IsRunning() const { return m_isRunning; }
    bool isPaused() const { CORE_ASSERT(m_isRunning); return m_isPaused; }
    void OnRuntimeStart();
    void OnRuntimeStop();
    void OnRuntimePause();
    void OnRuntimeContinue();
    void OnUpdateRuntime(float dt); // Update khi bấm Play

    [[nodiscard]] Entity CreateEntity(const std::string& name = "Entity");
    [[nodiscard]] Entity CreateEntityWithUUID(UUID id, const std::string& name);

    Entity GetEntity(entt::entity entityHandle);
    Entity GetEntity(UUID id);

    std::vector<Core::LightData> CollectLights() const;

private:
    entt::registry m_registry;
    std::unordered_map<UUID, entt::entity> m_entityMap;
    std::unique_ptr<Physics::PhysicsSystem> m_physicsSystem;
    bool m_isRunning = false;
    bool m_isPaused = false;

    friend class Entity;
    friend class ViewportRenderer;
    friend class EditorLayer;
};


} // namespace Core
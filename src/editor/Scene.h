#pragma once

#include "SceneNode.h"
#include "Components.h"
#include "physics/PhysicsSystem.h"
#include "resource/VertexType.h"
#include "render/Light.h"

namespace Core::Editor
{

class Scene
{
public:
    Scene();
    ~Scene() = default;

    void OnUpdate(float dt); // Update Editor (dùng gizmo, cam editor)

    // --- Runtime Lifecycle ---
    bool IsRunning() const { return m_isRunning; }
    void OnRuntimeStart();
    void OnRuntimeStop();
    void OnUpdateRuntime(float dt); // Update khi bấm Play

    std::vector<Core::LightData> CollectLights() const;

    SceneNode* GetRoot() const { return m_root.get(); }

private:
    template<typename Func>
    void TraverseScene(Func func) const
    {
        if (!m_root) return;
        std::queue<SceneNode*> q;
        q.push(m_root.get());
        while (!q.empty())
        {
            auto node = q.front();
            q.pop();
            
            func(node);
            
            for (const auto& child : node->GetChildren())
                q.push(child.get());
        }
    }

private:
    Scope<SceneNode> m_root;
    Scope<Physics::PhysicsSystem> m_physicsSystem;
    bool m_isRunning = false;
};

} // namespace Core
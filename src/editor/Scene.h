#pragma once

#include "SceneNode.h"
#include "LightComponent.h"
#include "RigidBodyComponent.h"
#include "physics/PhysicsSystem.h"
#include "resource/VertexType.h"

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

#ifdef DEBUG

public:
    std::vector<VertexType::VertexPosColor> DebugPoints;
    std::vector<VertexType::VertexPosColor> DebugLines;

#endif
};

} // namespace Core
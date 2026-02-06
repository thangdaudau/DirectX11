#pragma once

#include "math/Transform.h"
#include "NodeComponent.h"

namespace Core::Editor
{

class SceneNode
{
public:
    SceneNode(const std::string& name = "SceneNode");
    
    template<typename T, typename... Args>
    [[nodiscard]] T* AddComponent(Args&&... args)
    {
        static_assert(std::is_base_of<NodeComponent, T>::value, "T must inherit from NodeComponent");

        if (T* existing = GetComponent<T>()) {
            assert(false && "Duplicate NodeComponent: This SceneNode already has a component of type T!");
        }

        auto newComponent = CreateScope<T>(this, std::forward<Args>(args)...);
        T* ptr = newComponent.get();
        m_components.push_back(std::move(newComponent));
        return ptr;
    }

    template<typename T>
    [[nodiscard]] T* GetComponent() const
    {
        for (auto& comp : m_components)
        {
            // Dynamic cast để tìm đúng loại NodeComponent
            if (T* ptr = dynamic_cast<T*>(comp.get()))
                return ptr;
        }
        return nullptr;
    }

    void AddChild(Scope<SceneNode>&& child);
    void UpdateWorldTransform(DirectX::CXMMATRIX parentWorld);
    
    const DirectX::XMMATRIX& GetWorldMatrix() const { return m_worldMatrix; }
    const std::vector<Scope<SceneNode>>& GetChildren() const { return m_children; }

public:
    std::string Name;
    Math::Transform Transform;

private:
    SceneNode* m_parent = nullptr;
    std::vector<Scope<SceneNode>> m_children;
    std::vector<Scope<NodeComponent>> m_components;
    
    DirectX::XMMATRIX m_worldMatrix;
};

} // namespace Core
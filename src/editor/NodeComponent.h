#pragma once

namespace Core::Editor
{

// Forward declaration: Báo trước là có class SceneNode tồn tại
class SceneNode;

class NodeComponent
{
public:
    NodeComponent(SceneNode* owner) : m_owner(owner) {};
    virtual ~NodeComponent() = default;
    
    SceneNode* GetOwner() const { return m_owner; }

protected:
    SceneNode* m_owner = nullptr;
};

} // namespace Core::Editor
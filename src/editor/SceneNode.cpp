#include "SceneNode.h"

namespace Core::Editor
{

SceneNode::SceneNode(const std::string& name)
    : Name(name)
{
    m_worldMatrix = DirectX::XMMatrixIdentity();
}

void SceneNode::AddChild(Scope<SceneNode>&& child)
{
    if (child) {
        child->m_parent = this;
        m_children.push_back(std::move(child));
    }
}

void SceneNode::UpdateWorldTransform(DirectX::CXMMATRIX parentWorld)
{
    DirectX::XMMATRIX local = Transform.GetWorldMatrix();
    
    m_worldMatrix = local * parentWorld;

    for (auto& child : m_children) {
        child->UpdateWorldTransform(m_worldMatrix);
    }
}

} // namespace Core
#include "LightComponent.h"

namespace Core::Editor
{
//

LightComponent::LightComponent(SceneNode *owner)
 : NodeComponent(owner) {}

Core::LightData LightComponent::BuildRenderLight(const DirectX::XMMATRIX &worldMatrix)
{
    Core::LightData out = m_lightData;

    // Position (Point / Spot)
    if (out.Type != LightType::Directional)
    {
        DirectX::XMVECTOR pos = DirectX::XMVector3TransformCoord(
            DirectX::XMLoadFloat3(&m_lightData.Position), worldMatrix);
        DirectX::XMStoreFloat3(&out.Position, pos);
    }

    // Direction (Directional / Spot)
    if (out.Type != LightType::Point)
    {
        DirectX::XMVECTOR dir = DirectX::XMVector3TransformNormal(
            DirectX::XMLoadFloat3(&m_lightData.Direction), worldMatrix);
        dir = DirectX::XMVector3Normalize(dir);
        DirectX::XMStoreFloat3(&out.Direction, dir);
    }

    return out;
}

} // namespace Core::Editor

#pragma once

#include "render/Light.h"
#include "NodeComponent.h"

namespace Core::Editor {

class LightComponent : public NodeComponent
{
public:
    LightComponent(SceneNode* owner);

    void SetLightData(Core::LightData lightData) { m_lightData = lightData; }

    Core::LightData BuildRenderLight(const DirectX::XMMATRIX& worldMatrix);

    // Editor-only
    bool Selected = false;
    bool Visible = true;
    float GizmoScale = 1.0f;

private:
    Core::LightData m_lightData;
};

} // namespace Core::Editor

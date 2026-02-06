#pragma once

#include "render/Renderer.h"
#include "Scene.h"
#include "Camera.h"

namespace Core::Editor
{

class ViewportRenderer
{
public:
    static void Init(Renderer* renderer);
    
    // BeginScene giờ chỉ đơn giản là báo cho Renderer setup camera
    static void BeginScene(const CameraData& cameraData, const std::vector<Core::LightData>& lights);
    static void EndScene();

    static void SubmitScene(Scene* scene);

private:
    static void SubmitNodeRecursive(SceneNode* node);

private:
    static Renderer* s_renderer;
};

} // namespace Core
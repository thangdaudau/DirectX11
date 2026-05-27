#pragma once

#include "Scene.h"
#include "render/Renderer.h"
#include "editor/EditorCamera.h"

namespace Core
{

class ViewportRenderer
{
public:
    static void Init(Renderer* renderer);
    
    // BeginScene giờ chỉ đơn giản là báo cho Renderer setup camera
    static void BeginScene(const CameraData& cameraData, const std::vector<Core::LightData>& lights);
    static void SubmitScene(Scene* scene);
    static void EndScene();

private:
    static Renderer* s_renderer;
};

} // namespace Core
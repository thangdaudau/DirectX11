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
    
    static void BindFrameBuffer(FrameBuffer* frameBuffer);
    static void BeginScene(const CameraData& cameraData, const std::vector<Core::LightData>& lights);
    static void SubmitScene(Scene* scene);
    static void EndScene();
    static void UnbindFrameBuffer();

private:
    static Renderer* s_renderer;
    static FrameBuffer* s_currentFrameBuffer;
};

} // namespace Core
#include "ViewportRenderer.h"
#include "MeshComponent.h"
#include "memory/AssetManager.h"

namespace Core::Editor
{

Renderer* ViewportRenderer::s_renderer = nullptr;

void ViewportRenderer::Init(Renderer* renderer)
{
    s_renderer = renderer;
}

void ViewportRenderer::BeginScene(const CameraData& cameraData, const std::vector<Core::LightData>& lights)
{
    if (s_renderer)
    {
        // System đóng vai trò Bridge: Lấy data từ System Object -> Ném vào Renderer API
        s_renderer->SubmitFrameData(cameraData.View, cameraData.Projection);
        s_renderer->SubmitLighting(lights, cameraData.Position);
    }
}

// ... Các phần khác (EndScene, SubmitScene) giữ nguyên như cũ ...

void ViewportRenderer::EndScene() {}

void ViewportRenderer::SubmitScene(Scene* scene)
{
    if (!scene || !s_renderer) return;
    SubmitNodeRecursive(scene->GetRoot());
    for (auto point : scene->DebugPoints)
    {
        s_renderer->DrawDebugPoint(point.Position, point.Color);
    }
    for (int i = 0; i < (int)scene->DebugLines.size(); i += 2)
    {
        s_renderer->DrawDebugLine(scene->DebugLines[i].Position, scene->DebugLines[i + 1].Position, scene->DebugLines[i].Color);
    }
    s_renderer->FlushDebug();
}

void ViewportRenderer::SubmitNodeRecursive(SceneNode* node)
{
    if (!node) return;
    
    if (auto meshComp = node->GetComponent<MeshComponent>())
    {
        if (meshComp->IsVisible && meshComp->MeshHandle != AssetHandle_None)
        {
            Mesh* mesh = AssetManager::GetMesh(meshComp->MeshHandle);
            Material* material = AssetManager::GetMaterial(meshComp->MaterialHandle);
            if (mesh && material)
            {
                DrawCommand cmd;
                cmd.WorldTransform = node->GetWorldMatrix();
                cmd.MeshPtr = mesh;
                cmd.MatetrialPtr = material;
                cmd.VertexShaderPtr = AssetManager::GetVertexShaderPtr(material->GetVertexShader());
                cmd.PixelShaderPtr = AssetManager::GetPixelShaderPtr(material->GetPixelShader());
                
                s_renderer->Submit(cmd);
                s_renderer->Flush();
            }
        }
    }

    for (const auto& child : node->GetChildren())
    {
        SubmitNodeRecursive(child.get());
    }
}

} // namespace Core::Editor
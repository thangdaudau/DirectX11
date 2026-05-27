#include "ViewportRenderer.h"
#include "Components.h"
#include "memory/AssetManager.h"

namespace Core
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
    } else {
        CORE_ERROR("WHAT???");
    }
}

void ViewportRenderer::SubmitScene(Scene* scene)
{
    if (scene == nullptr) return;
    auto view = scene->m_registry.view<const MeshRendererComponent, const TransformComponent>();
    view.each([](entt::entity entity, const MeshRendererComponent& meshComp, const TransformComponent& transformComp) {
        if (!meshComp.IsVisible || meshComp.MeshHandle == AssetHandle_None) return;

        Mesh* mesh = AssetManager::GetMesh(meshComp.MeshHandle);
        Material* material = AssetManager::GetMaterial(meshComp.MaterialHandle);
        if (mesh && material)
        {
            DrawCommand cmd;
            cmd.WorldTransform = transformComp.WorldMatrixCache;
            cmd.VertexBufferPtr = mesh->GetVertexBuffer();
            cmd.IndexBufferPtr = mesh->GetIndexBuffer();
            cmd.VertexShaderPtr = AssetManager::GetVertexShaderPtr(material->GetVertexShaderHandle());
            cmd.PixelShaderPtr = AssetManager::GetPixelShaderPtr(material->GetPixelShaderHandle());
            cmd.MatetrialPtr = material;
            cmd.entityHandle = (uint32_t)entity;
            
            s_renderer->Submit(cmd);
        }
    });
    s_renderer->Flush();
}

void ViewportRenderer::EndScene() {}

} // namespace Core::Editor
#include "EditorLayer.h"
#include "Application.h"
#include "event/MouseEvent.h"
#include "scene/Entity.h"
#include "scene/Components.h"
#include "math/Transform.h"

namespace Core
{

EditorLayer::EditorLayer() : Layer("EditorLayer") {}

void EditorLayer::OnAttach()
{
    auto [width, height] = Application::Get().GetWindowSize();
    // Init FrameBuffer
    FrameBufferDesc fbDesc;
    fbDesc.Width = width;
    fbDesc.Height = height;
    m_frameBuffer = std::make_unique<FrameBuffer>(Application::Get().GetDirect3D(), fbDesc);
    
    // Init Camera (Scope)
    m_editorCamera = EditorCamera(width, height);
    m_editorCamera.SetPosition({ 10.0f, 10.0f, 10.0f });
    m_editorCamera.SetLookAt({0.0f, 0.0f, 0.0f});
}

void EditorLayer::OnDetach() {}

void EditorLayer::OnEvent(Event& e) {
    EventDispatcher dispatcher(e);

    dispatcher.Dispatch<MouseButtonPressedEvent>([this](MouseButtonPressedEvent& e) {
        if (e.GetMouseButton() == Mouse::ButtonLeft && m_viewportHovered && !ImGuizmo::IsOver() && !ImGuizmo::IsViewManipulateHovered())
        {
            int pixel = m_frameBuffer->ReadPixel((int)m_lastMousePos.x, (int)m_lastMousePos.y);
            entt::entity selectedEntity = pixel != -1 ? static_cast<entt::entity>(pixel) : entt::null;
            SetSelectedEntity(selectedEntity);
        }
        return false;
    });
}

void EditorLayer::OnUpdate(float dt)
{
    // Resize Framebuffer logic
    const auto& spec = m_frameBuffer->GetSpecification();
    if (m_viewportSize.x > 0.0f && m_viewportSize.y > 0.0f &&
        (spec.Width != (int)m_viewportSize.x || spec.Height != (int)m_viewportSize.y))
    {
        m_frameBuffer->Resize((int)m_viewportSize.x, (int)m_viewportSize.y);
        m_editorCamera.OnResize((int)m_viewportSize.x, (int)m_viewportSize.y);
    }

    // Update Camera
    if (m_viewportFocused || m_viewportHovered) 
        m_editorCamera.OnUpdate(dt);

    // SUBMIT xuống Application
    RenderView view;
    view.Camera = m_editorCamera.GetCameraData();
    view.Lights = Application::Get().GetScene()->CollectLights();
    view.TargetBuffer = m_frameBuffer.get();
    
    Application::Get().SubmitRenderView(std::move(view));
}

void EditorLayer::OnImGuiRender()
{
    // static bool show = true;
    // if (show) ImGui::ShowDemoWindow(&show);
    Viewport();
    Inspector();
    Hierarchy();
}

void EditorLayer::SetSelectedEntity(entt::entity selectedEntity)
{
    if (m_selectedEntity == selectedEntity) return;
    m_selectedEntity = selectedEntity;
    if (m_selectedEntity != entt::null)
    {
        Entity entity = Application::Get().GetScene()->GetEntity(m_selectedEntity);
        auto [pitch, yaw, roll] = Math::QuaternionToPitchYawRoll(entity.GetComponent<TransformComponent>().QuaternionRotation);
        m_rotationCache[0] = DirectX::XMConvertToDegrees(pitch);
        m_rotationCache[1] = DirectX::XMConvertToDegrees(yaw);
        m_rotationCache[2] = DirectX::XMConvertToDegrees(roll);
    }
}

// ===========================================================================================================
// Panel
// ===========================================================================================================
void EditorLayer::Viewport()
{
    ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2{ 0, 0 });
    ImGui::Begin("Viewport");

    m_viewportFocused = ImGui::IsWindowFocused();
    m_viewportHovered = ImGui::IsWindowHovered();

    m_viewportSize = ImGui::GetContentRegionAvail();

    ImVec2 mousePos = ImGui::GetMousePos();                     // Global mouse position
    ImVec2 cursorScreenPos = ImGui::GetCursorScreenPos();       // Without title Bar (actual viewport)
    m_lastMousePos = ImVec2(mousePos.x - cursorScreenPos.x, mousePos.y - cursorScreenPos.y);
    
    // Render Texture từ FBO lên ImGui
    uint64_t textureID = (uint64_t)m_frameBuffer->GetShaderResourceView();
    ImGui::Image((ImTextureID)textureID, ImVec2{ m_viewportSize.x, m_viewportSize.y });


    // ======================================================================
    // Gizmo
    // ======================================================================
    ImGuizmo::SetDrawlist();
    ImGuizmo::SetOrthographic(false);
    ImGuizmo::SetRect(cursorScreenPos.x, cursorScreenPos.y, m_viewportSize.x, m_viewportSize.y);
    
    DirectX::XMFLOAT4X4 viewMatrix = m_editorCamera.GetViewMatrix();
    DirectX::XMFLOAT4X4 projectionMatrix = m_editorCamera.GetProjectionMatrix();
    DirectX::XMFLOAT4X4 identityMatrix; DirectX::XMStoreFloat4x4(&identityMatrix, DirectX::XMMatrixIdentity());
    
    if (m_selectedEntity != entt::null)
    {
        Scene* scene = Application::Get().GetScene();
        Entity entity = scene->GetEntity(m_selectedEntity);
        auto& transformComp = entity.GetComponent<TransformComponent>();
        DirectX::XMFLOAT4X4 entityWorldMatrix; DirectX::XMStoreFloat4x4(&entityWorldMatrix, transformComp.WorldMatrixCache);

        // Chuẩn bị dữ liệu cho ImGuizmo::ViewManipulate
        DirectX::XMVECTOR vCamPos = DirectX::XMLoadFloat3(&m_editorCamera.GetPosition());
        DirectX::XMVECTOR vEntPos = DirectX::XMLoadFloat3(&transformComp.Position);
        DirectX::XMVECTOR vDist = DirectX::XMVector3Length(DirectX::XMVectorSubtract(vCamPos, vEntPos));
        float cameraDistance = DirectX::XMVectorGetX(vDist);
        float viewSize = 128.0f;
        ImVec2 miniviewPos = ImVec2(cursorScreenPos.x + m_viewportSize.x - viewSize, cursorScreenPos.y);

        // Thao tác
        ImGuizmo::ViewManipulate((float*)&viewMatrix, cameraDistance, miniviewPos, ImVec2(viewSize, viewSize), 0x10101010);
        if (ImGuizmo::Manipulate((float*)&viewMatrix, (float*)&projectionMatrix, m_gizmoOperation, m_gizmoMode, (float*)&entityWorldMatrix))
        {
            transformComp.WorldMatrixCache = DirectX::XMLoadFloat4x4(&entityWorldMatrix);
            Math::DecomposeWorldMatrix(transformComp.WorldMatrixCache, &transformComp.Position, &transformComp.QuaternionRotation, &transformComp.Scale);
            auto [pitch, yaw, roll] = Math::QuaternionToPitchYawRoll(entity.GetComponent<TransformComponent>().QuaternionRotation);
            m_rotationCache[0] = DirectX::XMConvertToDegrees(pitch);
            m_rotationCache[1] = DirectX::XMConvertToDegrees(yaw);
            m_rotationCache[2] = DirectX::XMConvertToDegrees(roll);
        }
        m_editorCamera.SetViewMatrix(viewMatrix);
        
        // ImGuizmo::DrawCubes((float*)&viewMatrix, (float*)&projectionMatrix, (float*)&entityWorldMatrix, 1);
    }
    // ImGuizmo::DrawGrid((float*)&viewMatrix, (float*)&projectionMatrix, (float*)&identityMatrix, 100.0f);

    ImGui::End();
    ImGui::PopStyleVar();
}

void EditorLayer::Inspector()
{
    ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2{ 0, 0 });
    ImGui::Begin("Inspector");

    if (m_selectedEntity != entt::null)
    {
        Scene* scene = Application::Get().GetScene();
        Entity entity = scene->GetEntity(m_selectedEntity);
        
        // ======================================================================
        // [Entity's name input text] [Add Component Button]
        // ======================================================================
        std::string& name = entity.GetComponent<TagComponent>().Name;
        static char buffer[256];
        strcpy_s(buffer, name.data());

        ImGui::SetCursorPosY(ImGui::GetCursorPosY() + 4);
        ImGui::PushFont(nullptr, ImGui::GetFontSize() + 5);
        if (ImGui::InputText("##EntityTag", buffer, sizeof(buffer), ImGuiInputTextFlags_AutoSelectAll))
        {
            name = buffer;
        }
        ImGui::PopFont();

        ImGui::SameLine();

        const char* items[] = { "Option A", "Option B", "Option C", "Option D" };
        static int selectedItemIdx = -1;
        if (ImGui::Button("Add Component", ImVec2(ImGui::GetContentRegionAvail().x, ImGui::GetItemRectSize().y)))
        {
            ImGui::OpenPopup("Add Component Popup");
        }
        ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(5.0f, 6.0f));
        ImGui::PushStyleVar(ImGuiStyleVar_ItemSpacing, ImVec2(0.0f, 6.0f));
        ImGui::PushFont(nullptr, ImGui::GetFontSize() + 5);
        if (ImGui::BeginPopup("Add Component Popup"))
        {
            for (int i = 0; i < IM_ARRAYSIZE(items); i++)
            {
                if (ImGui::Selectable(items[i], false, 0))
                {
                    selectedItemIdx = i;
                    ImGui::CloseCurrentPopup();
                }
            }
            ImGui::EndPopup();
        }
        ImGui::PopFont();
        ImGui::PopStyleVar();
        ImGui::PopStyleVar();

        // ======================================================================
        // Transform Component
        // ======================================================================
        if (ImGui::CollapsingHeader("Transform", ImGuiTreeNodeFlags_DefaultOpen))
        {
            ImGui::PushStyleVar(ImGuiStyleVar_ItemSpacing, ImVec2(0, 2));
            ImGui::Indent();
            auto& transform = entity.GetComponent<TransformComponent>();
            float speed = 1.0f / 128.0f;

            ImVec4 colors[3] = {
                { 0.8f, 0.2f, 0.2f, 0.7f }, // X
                { 0.2f, 0.8f, 0.2f, 0.7f }, // Y
                { 0.2f, 0.2f, 0.8f, 0.7f }  // Z
            };

            float labelWidth = 100.0f;
            float spacing = ImGui::GetStyle().ItemSpacing.x;
            float availWidth = ImGui::GetContentRegionAvail().x;
            float itemWidth = (availWidth - labelWidth - spacing * 2) / 3.0f;
            float startX = ImGui::GetCursorPosX() + labelWidth;

            const char* headers[] = { "X", "Y", "Z" };
            float headerY = ImGui::GetCursorPosY(); // KHÓA CỨNG Y TẠI ĐÂY
            
            for (int i = 0; i < 3; ++i)
            {
                ImGui::SetCursorPos({ startX + i * (itemWidth + spacing), headerY });

                ImVec2 pos = ImGui::GetCursorScreenPos();
                ImVec2 size = { itemWidth, ImGui::GetFrameHeight() };
                
                // Tô nền
                ImGui::GetWindowDrawList()->AddRectFilled(pos, { pos.x + size.x, pos.y + size.y }, ImGui::GetColorU32(colors[i]));
                
                // Căn giữa text
                ImVec2 textSize = ImGui::CalcTextSize(headers[i]);
                ImGui::SetCursorScreenPos({ pos.x + (size.x - textSize.x) * 0.5f, pos.y + (size.y - textSize.y) * 0.5f });
                ImGui::TextUnformatted(headers[i]);
                
                // Reset ScreenPos về gốc của cell, nhét 1 khối Dummy để ImGui tự động cộng size.y + padding cho dòng tiếp theo
                ImGui::SetCursorScreenPos(pos);
                ImGui::Dummy(size);
            }

            auto DrawTransformRow = [&](const char* label, float* values, float reset_value, float v_speed, float v_min, float v_max, const char* format, ImGuiSliderFlags flags = 0) -> bool {
                bool rowChanged = false;
                ImGui::PushID(label);

                // Cột Label
                ImGui::AlignTextToFramePadding();
                ImGui::TextUnformatted(label);
                
                ImGui::SameLine();
                
                // KHÓA CỨNG Y CHO 3 CONTROL
                float controlY = ImGui::GetCursorPosY();

                for (int i = 0; i < 3; ++i)
                {
                    ImGui::SetCursorPos({ startX + i * (itemWidth + spacing), controlY });
                    ImGui::PushID(i);

                    ImVec2 markerSize = { 5.0f, ImGui::GetFrameHeight() };
                    if (ImGui::ColorButton("##Marker", colors[i], ImGuiColorEditFlags_NoTooltip | ImGuiColorEditFlags_NoBorder, markerSize))
                    {
                        values[i] = reset_value;
                        rowChanged |= true;
                    }
                    if (ImGui::IsItemHovered())
                    {
                        ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(4.0f, 4.0f));
                        ImGui::PushStyleColor(ImGuiCol_PopupBg, ImVec4(0.1f, 0.1f, 0.1f, 1.0f));
                        ImGui::SetTooltip("Reset to %.1f", reset_value);
                        ImGui::SetMouseCursor(ImGuiMouseCursor_Hand);
                        ImGui::PopStyleColor();
                        ImGui::PopStyleVar();
                    }
                    ImGui::SameLine(0, 0);
                    ImGui::SetNextItemWidth(itemWidth - markerSize.x);
                    rowChanged |= ImGui::DragFloat("##Drag", &values[i], v_speed, v_min, v_max, format, flags);

                    ImGui::PopID();
                }
                
                ImGui::PopID();
                return rowChanged;
            };

            if (DrawTransformRow("Position", (float*)&transform.Position, 0.0f, speed, 0.0f, 0.0f, "%.3f"))
            {
                m_gizmoOperation = ImGuizmo::TRANSLATE;
                m_gizmoMode = ImGuizmo::WORLD;
            }

            float oldRotation[3] = { m_rotationCache[0], m_rotationCache[1], m_rotationCache[2] };
            if (DrawTransformRow("Rotation", m_rotationCache, 0.0f, 0.5f, -180.0f, 180.0f, "%.3f", ImGuiSliderFlags_WrapAround))
            {
                m_gizmoOperation = ImGuizmo::TRANSLATE;
                m_gizmoMode = ImGuizmo::LOCAL;

                float pitch = DirectX::XMConvertToRadians(m_rotationCache[0]);
                float yaw   = DirectX::XMConvertToRadians(m_rotationCache[1]);
                float roll  = DirectX::XMConvertToRadians(m_rotationCache[2]);
                DirectX::XMVECTOR newQuat = DirectX::XMQuaternionRotationRollPitchYaw(pitch, yaw, roll);
                newQuat = DirectX::XMQuaternionNormalize(newQuat);
                DirectX::XMStoreFloat4(&transform.QuaternionRotation, newQuat);
            }

            if (DrawTransformRow("Scale", (float*)&transform.Scale, 1.0f, speed, 0.001f, 100.0f, "%.3f"))
            {
                m_gizmoOperation = ImGuizmo::SCALE;
                m_gizmoMode = ImGuizmo::LOCAL;
            }

            ImGui::Unindent();
            ImGui::PopStyleVar();
        }
        
    }

    ImGui::End();
    ImGui::PopStyleVar();
}

void EditorLayer::Hierarchy()
{
    ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(0, 0));
    ImGui::Begin("Hierarchy");

    Scene* scene = Application::Get().GetScene();
    const entt::registry& registry = scene->m_registry;

    auto view = registry.view<const TagComponent>();
    view.each([&](entt::entity entity, const TagComponent& tagComp) {
        ImGui::PushID(static_cast<int>(entity));
        bool isSelectedBefore = m_selectedEntity == entity;
        if (ImGui::TreeNodeEx(tagComp.Name.c_str(), isSelectedBefore ? ImGuiTreeNodeFlags_Selected : 0))
        {
            ImGui::TreePop();
        }
        if (ImGui::IsItemClicked(ImGuiMouseButton_Left) && ImGui::IsMouseDoubleClicked(ImGuiMouseButton_Left))
        {
            SetSelectedEntity(entity);
        }
        ImGui::PopID();
    });

    ImGui::End();
    ImGui::PopStyleVar();
}

} // namespace Core
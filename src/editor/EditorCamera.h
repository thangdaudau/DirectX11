#pragma once

#include "render/Views.h"

namespace Core
{

class EditorCamera
{
public:
    EditorCamera() = default;
    EditorCamera(int width, int height);

    void OnUpdate(float dt);
    void OnResize(int width, int height);
    
    DirectX::XMFLOAT4X4 GetViewMatrix() const;
    DirectX::XMFLOAT4X4 GetProjectionMatrix() const;
    void SetViewMatrix(const DirectX::XMFLOAT4X4& viewMatrix);

    // Dùng const reference để tránh copy vô nghĩa
    void SetPosition(const DirectX::XMFLOAT3& position);
    void SetLookAt(const DirectX::XMFLOAT3& target);
    void SetDirection(const DirectX::XMFLOAT3& direction);
    
    // Cung cấp các vector này để làm chức năng WASD di chuyển
    const DirectX::XMFLOAT3& GetPosition() const { return m_position; }
    const DirectX::XMFLOAT3& GetDirection() const { return m_direction; }
    const DirectX::XMFLOAT3& GetRight() const { return m_right; }
    const DirectX::XMFLOAT3& GetUp() const { return m_up; }

    CameraData GetCameraData() const { return {m_viewMatrix, m_projectionMatrix, m_position}; }

private:
    void UpdateView();
    void UpdateProjection();

private:
    // !!! Cảnh báo: thằng này align(16)
    DirectX::XMMATRIX m_viewMatrix = DirectX::XMMatrixIdentity();
    // !!! Cảnh báo: thằng này align(16)
    DirectX::XMMATRIX m_projectionMatrix = DirectX::XMMatrixIdentity();

    DirectX::XMFLOAT3 m_position = { 0.0f, 0.0f, 0.0f };
    
    DirectX::XMFLOAT3 m_direction = { 0.0f, 0.0f, 1.0f };
    DirectX::XMFLOAT3 m_right = { 1.0f, 0.0f, 0.0f };
    DirectX::XMFLOAT3 m_up    = { 0.0f, 1.0f, 0.0f };

    float m_pitch = 0.0f;
    float m_yaw = 0.0f;

    float m_fov = 45.0f;
    float m_aspectRatio = 1.0f;
    float m_nearClip = 0.1f;
    float m_farClip = 360.0f;
    
    float m_viewportWidth = 1280.0f;
    float m_viewportHeight = 720.0f;
};

} // namespace Core
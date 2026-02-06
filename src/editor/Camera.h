#pragma once

#include "math/Transform.h"

namespace Core::Editor
{

struct CameraData
{
    DirectX::XMMATRIX View;
    DirectX::XMMATRIX Projection;
    DirectX::XMFLOAT3 Position;
};

class Camera
{
public:
    Camera(int width, int height);

    void OnUpdate(float dt);
    void OnResize(int width, int height);

    void SetPosition(DirectX::XMFLOAT3 position);
    void SetLookAt(DirectX::XMFLOAT3 position);
    void SetFront(DirectX::XMFLOAT3 frontVector);

    DirectX::XMMATRIX GetViewMatrix() const;
    DirectX::XMMATRIX GetProjectionMatrix() const;

    CameraData BuildData() const { return CameraData{m_viewMatrix, m_projectionMatrix, m_transform.Position}; }

private:
    void UpdateView();
    void UpdateProjection();

private:
    Math::Transform m_transform; 

    // Vẫn cần lưu Yaw/Pitch riêng để xử lý Input chuột cho mượt (tránh Gimbal lock/Roll trôi)
    float m_pitch = 0.0f;
    float m_yaw = 0.0f;

    float m_fov = 45.0f;
    float m_aspectRatio;
    float m_nearClip = 0.1f;
    float m_farClip = 360.0f;

    DirectX::XMMATRIX m_viewMatrix;
    DirectX::XMMATRIX m_projectionMatrix;
    float m_viewportWidth;
    float m_viewportHeight;
};

} // namespace Core::Editor
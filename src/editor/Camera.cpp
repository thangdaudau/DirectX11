#include "Camera.h"
#include "input/Input.h"
#include <algorithm>
#include <cmath>

namespace Core::Editor
{

Camera::Camera(int width, int height)
: m_viewportWidth((float)width), m_viewportHeight((float)height), m_aspectRatio((float)width / (float)height)
{
    UpdateView();
    UpdateProjection();
}

void Camera::OnUpdate(float dt)
{
    // --- 1. XỬ LÝ XOAY ---
    static std::pair<float, float> lastMouse = Input::GetMousePosition();
    std::pair<float, float> currentMouse = Input::GetMousePosition();

    float xOffset = currentMouse.first - lastMouse.first;
    float yOffset = lastMouse.second - currentMouse.second;
    lastMouse = currentMouse;

    if (Input::IsMouseButtonPressed(Mouse::ButtonLeft))
    {
        float sensitivity = 0.04f * dt;
        m_yaw -= xOffset * sensitivity;
        m_pitch += yOffset * sensitivity;
        m_pitch = std::clamp(m_pitch, -DirectX::XM_PIDIV2 + 0.1f, DirectX::XM_PIDIV2 - 0.1f);
    }
    
    m_transform.SetRotationFromEuler(m_pitch, m_yaw, 0.0f);

    // --- 2. XỬ LÝ DI CHUYỂN ---
    if (Input::IsMouseButtonPressed(Mouse::ButtonLeft))
    {
        float velocity = 5.0f * dt;
        if (Input::IsKeyPressed(Key::LeftShift)) velocity *= 3.0f;

        DirectX::XMVECTOR qRot = DirectX::XMLoadFloat4(&m_transform.QuaternionRotation);
        DirectX::XMVECTOR vForward = DirectX::XMVector3Rotate(DirectX::XMVectorSet(0.0f, 0.0f, 1.0f, 0.0f), qRot);
        vForward = DirectX::XMVector3Normalize(DirectX::XMVectorSetY(vForward, 0.0f));
        DirectX::XMVECTOR vRight   = DirectX::XMVector3Rotate(DirectX::XMVectorSet(1.0f, 0.0f, 0.0f, 0.0f), qRot);
        DirectX::XMVECTOR vWorldUp = DirectX::XMVectorSet(0.0f, 1.0f, 0.0f, 0.0f); // World Up

        DirectX::XMVECTOR pos = DirectX::XMLoadFloat3(&m_transform.Position);

        if (Input::IsKeyPressed(Key::W)) pos = DirectX::XMVectorAdd(pos, DirectX::XMVectorScale(vForward, velocity));
        if (Input::IsKeyPressed(Key::S)) pos = DirectX::XMVectorSubtract(pos, DirectX::XMVectorScale(vForward, velocity));
        if (Input::IsKeyPressed(Key::D)) pos = DirectX::XMVectorAdd(pos, DirectX::XMVectorScale(vRight, velocity));
        if (Input::IsKeyPressed(Key::A)) pos = DirectX::XMVectorSubtract(pos, DirectX::XMVectorScale(vRight, velocity));
        if (Input::IsKeyPressed(Key::E)) pos = DirectX::XMVectorAdd(pos, DirectX::XMVectorScale(vWorldUp, velocity));
        if (Input::IsKeyPressed(Key::Q)) pos = DirectX::XMVectorSubtract(pos, DirectX::XMVectorScale(vWorldUp, velocity));

        DirectX::XMStoreFloat3(&m_transform.Position, pos);
    }

    UpdateView();
}

void Camera::OnResize(int width, int height)
{
    if (width == 0 || height == 0) return;
    m_viewportWidth = (float)width;
    m_viewportHeight = (float)height;
    m_aspectRatio = m_viewportWidth / m_viewportHeight;
    UpdateProjection();
}

void Camera::SetPosition(DirectX::XMFLOAT3 position)
{
    m_transform.Position = position;
}

void Camera::SetLookAt(DirectX::XMFLOAT3 position)
{
    SetFront({
        position.x - m_transform.Position.x,
        position.y - m_transform.Position.y,
        position.z - m_transform.Position.z
    });
}

void Camera::SetFront(DirectX::XMFLOAT3 frontVector)
{
    DirectX::XMStoreFloat3(&frontVector, DirectX::XMVector3Normalize(DirectX::XMLoadFloat3(&frontVector)));
    m_pitch = asinf(-frontVector.y);
    m_pitch = std::clamp(m_pitch, -DirectX::XM_PIDIV2 + 0.1f, DirectX::XM_PIDIV2 - 0.1f);
    m_yaw = atan2f(frontVector.x, frontVector.z);
    m_transform.SetRotationFromEuler(m_pitch, m_yaw, 0.0f);
}

void Camera::UpdateView()
{
    DirectX::XMMATRIX worldMatrix = m_transform.GetWorldMatrix();
    m_viewMatrix = DirectX::XMMatrixInverse(nullptr, worldMatrix);
}

void Camera::UpdateProjection()
{
    m_projectionMatrix = DirectX::XMMatrixPerspectiveFovLH(
        DirectX::XMConvertToRadians(m_fov), m_aspectRatio, m_nearClip, m_farClip);
}

DirectX::XMMATRIX Camera::GetViewMatrix() const { return m_viewMatrix; }
DirectX::XMMATRIX Camera::GetProjectionMatrix() const { return m_projectionMatrix; }

} // namespace Core
#include "EditorCamera.h"
#include "input/Input.h"

namespace Core
{

EditorCamera::EditorCamera(int width, int height)
{
    OnResize(width, height);
    UpdateView();
}

void EditorCamera::OnUpdate(float dt)
{
    // --- 1. XỬ LÝ XOAY ---
    static std::pair<float, float> lastMouse = Input::GetMousePosition();
    std::pair<float, float> currentMouse = Input::GetMousePosition();

    // float xOffset = currentMouse.first - lastMouse.first;
    // float yOffset = lastMouse.second - currentMouse.second;
    lastMouse = currentMouse;

    // Giả định bạn có hàm này, nếu logic input sai thì tự sửa
    /*
    if (Input::IsMouseButtonPressed(Mouse::ButtonRight)) 
    {
        // Lời khuyên: sensitivity nên tách ra làm config riêng.
        // dt nhân vào sensitivity chuột là cực kỳ rủi ro nếu framerate drop. Chuột sẽ bị giật.
        float sensitivity = 0.002f; 
        m_yaw -= xOffset * sensitivity; 
        m_pitch += yOffset * sensitivity;
        
        // Khóa m_pitch để không lật ngược camera (Gimbal lock)
        m_pitch = std::clamp(m_pitch, -DirectX::XM_PIDIV2 + 0.1f, DirectX::XM_PIDIV2 - 0.1f);
    }
    */

    // --- 2. XỬ LÝ DI CHUYỂN ---
    // TODO: Dùng m_front, m_right, m_up để tịnh tiến m_position
    // Ví dụ: m_position.x += m_front.x * moveSpeed * dt;

    // Cập nhật lại View sau khi xoay/di chuyển
    UpdateView();
}

void EditorCamera::OnResize(int width, int height)
{
    if (width == 0 || height == 0) return;
    
    m_viewportWidth = (float)width;
    m_viewportHeight = (float)height;
    m_aspectRatio = m_viewportWidth / m_viewportHeight;
    
    UpdateProjection();
}

DirectX::XMFLOAT4X4 EditorCamera::GetViewMatrix() const
{
    DirectX::XMFLOAT4X4 viewMatrix;
    DirectX::XMStoreFloat4x4(&viewMatrix, m_viewMatrix);
    return viewMatrix;
}

DirectX::XMFLOAT4X4 EditorCamera::GetProjectionMatrix() const
{
    DirectX::XMFLOAT4X4 projectionMatrix;
    DirectX::XMStoreFloat4x4(&projectionMatrix, m_projectionMatrix);
    return projectionMatrix;
}

void EditorCamera::SetViewMatrix(const DirectX::XMFLOAT4X4 &viewMatrix)
{
    // Load View Matrix và gán cho m_viewMatrix (Chú ý: m_viewMatrix là XMMATRIX, không gán '=' trực tiếp được)
    m_viewMatrix = DirectX::XMLoadFloat4x4(&viewMatrix);

    // Nghịch đảo lấy World Matrix
    DirectX::XMVECTOR det;
    DirectX::XMMATRIX invView = DirectX::XMMatrixInverse(&det, m_viewMatrix);

    DirectX::XMFLOAT4X4 worldMatrix;
    DirectX::XMStoreFloat4x4(&worldMatrix, invView);

    // Trích xuất Right, Up, Direction và Position trực tiếp từ các hàng
    m_right     = { worldMatrix._11, worldMatrix._12, worldMatrix._13 };
    m_up        = { worldMatrix._21, worldMatrix._22, worldMatrix._23 };
    m_direction = { worldMatrix._31, worldMatrix._32, worldMatrix._33 };
    m_position  = { worldMatrix._41, worldMatrix._42, worldMatrix._43 };

    // Tính toán lại Pitch và Yaw từ Direction
    m_pitch = std::asin(std::clamp(-m_direction.y, -1.0f, 1.0f));
    m_pitch = std::clamp(m_pitch, -DirectX::XM_PIDIV2 + 1e-4f, DirectX::XM_PIDIV2 - 1e-4f);
    m_yaw   = std::atan2(m_direction.x, m_direction.z);
}

void EditorCamera::SetPosition(const DirectX::XMFLOAT3& position)
{
    m_position = position;
    UpdateView();
}

void EditorCamera::SetLookAt(const DirectX::XMFLOAT3& target)
{
    DirectX::XMVECTOR p = DirectX::XMLoadFloat3(&m_position);
    DirectX::XMVECTOR t = DirectX::XMLoadFloat3(&target);
    DirectX::XMVECTOR dir = DirectX::XMVectorSubtract(t, p);
    
    DirectX::XMFLOAT3 front;
    DirectX::XMStoreFloat3(&front, dir);
    SetDirection(front);
}

void EditorCamera::SetDirection(const DirectX::XMFLOAT3& direction)
{
    DirectX::XMVECTOR f = DirectX::XMLoadFloat3(&direction);
    f = DirectX::XMVector3Normalize(f);
    
    DirectX::XMFLOAT3 fn;
    DirectX::XMStoreFloat3(&fn, f);

    // Tính toán Pitch / Yaw từ vector hướng chuẩn
    m_pitch = std::asin(-fn.y); 
    m_pitch = std::clamp(m_pitch, -DirectX::XM_PIDIV2 + 1e-4f, DirectX::XM_PIDIV2 - 1e-4f);
    m_yaw   = std::atan2(fn.x, fn.z);
    
    UpdateView();
}

void EditorCamera::UpdateView()
{
    DirectX::XMMATRIX rotationMatrix = DirectX::XMMatrixRotationRollPitchYaw(m_pitch, m_yaw, 0.0f);

    DirectX::XMVECTOR defaultForward = DirectX::XMVectorSet(0.0f, 0.0f, 1.0f, 0.0f);
    DirectX::XMVECTOR defaultUp = DirectX::XMVectorSet(0.0f, 1.0f, 0.0f, 0.0f);

    DirectX::XMVECTOR direction = DirectX::XMVector3TransformNormal(defaultForward, rotationMatrix);
    DirectX::XMVECTOR up = DirectX::XMVector3TransformNormal(defaultUp, rotationMatrix);
    DirectX::XMVECTOR right = DirectX::XMVector3Normalize(DirectX::XMVector3Cross(up, direction));

    DirectX::XMStoreFloat3(&m_direction, direction);
    DirectX::XMStoreFloat3(&m_up, up);
    DirectX::XMStoreFloat3(&m_right, right);

    DirectX::XMVECTOR position = DirectX::XMLoadFloat3(&m_position);

    // Xây dựng View Matrix trực tiếp bằng LookTo, KHÔNG dùng Inverse(World)
    m_viewMatrix = DirectX::XMMatrixLookToLH(position, direction, up);
}

void EditorCamera::UpdateProjection()
{
    m_projectionMatrix = DirectX::XMMatrixPerspectiveFovLH(
        DirectX::XMConvertToRadians(m_fov), m_aspectRatio, m_nearClip, m_farClip);
}

} // namespace Core
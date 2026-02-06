#pragma once

namespace Core::Math
{

struct Transform
{
    DirectX::XMFLOAT3 Position              = { 0.0f, 0.0f, 0.0f };
    DirectX::XMFLOAT4 QuaternionRotation    = { 0.0f, 0.0f, 0.0f, 1.0f }; // Identity Quat
    DirectX::XMFLOAT3 Scale                 = { 1.0f, 1.0f, 1.0f };

    // Helper: Get World Matrix
    DirectX::XMMATRIX GetWorldMatrix() const
    {
        DirectX::XMMATRIX mScale = DirectX::XMMatrixScaling(Scale.x, Scale.y, Scale.z);
        // Load Quaternion từ XMFLOAT4
        DirectX::XMVECTOR q = DirectX::XMLoadFloat4(&QuaternionRotation);
        DirectX::XMMATRIX mRot = DirectX::XMMatrixRotationQuaternion(DirectX::XMQuaternionNormalize(q));
        DirectX::XMMATRIX mTrans = DirectX::XMMatrixTranslation(Position.x, Position.y, Position.z);

        return mScale * mRot * mTrans;
    }

    // --- Rotation Helpers (Dùng Quaternion để tránh Gimbal Lock) ---

    void RotateLocal(float dPitch, float dYaw, float dRoll)
    {
        DirectX::XMVECTOR qDelta = DirectX::XMQuaternionRotationRollPitchYaw(dPitch, dYaw, dRoll);
        DirectX::XMVECTOR qCurrent = DirectX::XMLoadFloat4(&QuaternionRotation);
        
        // Local: Multiply Delta * Current
        DirectX::XMStoreFloat4(&QuaternionRotation, 
            DirectX::XMQuaternionNormalize(DirectX::XMQuaternionMultiply(qDelta, qCurrent)));
    }

    void RotateGlobal(float dPitch, float dYaw, float dRoll)
    {
        DirectX::XMVECTOR qDelta = DirectX::XMQuaternionRotationRollPitchYaw(dPitch, dYaw, dRoll);
        DirectX::XMVECTOR qCurrent = DirectX::XMLoadFloat4(&QuaternionRotation);

        // Global: Multiply Current * Delta
        DirectX::XMStoreFloat4(&QuaternionRotation, 
            DirectX::XMQuaternionNormalize(DirectX::XMQuaternionMultiply(qCurrent, qDelta)));
    }

    // --- Euler Conversion (Chỉ dùng cho Editor UI) ---
    
    DirectX::XMFLOAT3 GetEulerAngles() const
    {
        DirectX::XMFLOAT4 q = QuaternionRotation;
        
        // Thuật toán convert Quat -> Euler (Standard)
        float sinr_cosp = 2 * (q.w * q.x + q.y * q.z);
        float cosr_cosp = 1 - 2 * (q.x * q.x + q.y * q.y);
        float roll = std::atan2(sinr_cosp, cosr_cosp);

        float sinp = 2 * (q.w * q.y - q.z * q.x);
        float pitch = 0;
        if (std::abs(sinp) >= 1)
            pitch = std::copysign(DirectX::XM_PI / 2, sinp);
        else
            pitch = std::asin(sinp);

        float siny_cosp = 2 * (q.w * q.z + q.x * q.y);
        float cosy_cosp = 1 - 2 * (q.y * q.y + q.z * q.z);
        float yaw = std::atan2(siny_cosp, cosy_cosp);

        return { pitch, yaw, roll };
    }

    void SetRotationFromEuler(float pitch, float yaw, float roll)
    {
        DirectX::XMStoreFloat4(&QuaternionRotation, 
            DirectX::XMQuaternionRotationRollPitchYaw(pitch, yaw, roll));
    }
};

} // namespace Core::Math
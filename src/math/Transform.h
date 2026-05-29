#pragma once

namespace Core::Math
{

inline DirectX::XMMATRIX ComputeWorldMatrix(
    const DirectX::XMFLOAT3& position, 
    const DirectX::XMFLOAT4& quaternionRotation, 
    const DirectX::XMFLOAT3& scale)
{
    DirectX::XMMATRIX mScale = DirectX::XMMatrixScaling(scale.x, scale.y, scale.z);
    DirectX::XMVECTOR q = DirectX::XMLoadFloat4(&quaternionRotation);
    DirectX::XMMATRIX mRot = DirectX::XMMatrixRotationQuaternion(DirectX::XMQuaternionNormalize(q));
    DirectX::XMMATRIX mTrans = DirectX::XMMatrixTranslation(position.x, position.y, position.z);

    return mScale * mRot * mTrans;
}

inline void DecomposeWorldMatrix(
    DirectX::XMMATRIX worldMatrix,
    DirectX::XMFLOAT3* position, 
    DirectX::XMFLOAT4* quaternionRotation, 
    DirectX::XMFLOAT3* scale)
{
    CORE_ASSERT(position && quaternionRotation && scale, "Tất cả đều không được là nullptr");
    DirectX::XMVECTOR vScale;
    DirectX::XMVECTOR vRotQuat;
    DirectX::XMVECTOR vTrans;
    bool success = DirectX::XMMatrixDecompose(&vScale, &vRotQuat, &vTrans, worldMatrix);
    CORE_ASSERT(success, "Ma trận suy biến (ví dụ: Scale = 0 ở một trục nào đó)");

    DirectX::XMStoreFloat3(position, vTrans);
    DirectX::XMStoreFloat4(quaternionRotation, vRotQuat);
    DirectX::XMStoreFloat3(scale, vScale);
}

inline DirectX::XMFLOAT3 QuaternionToPitchYawRoll(const DirectX::XMFLOAT4& q)
{
    float pitch, yaw, roll;

    // Pitch (X) - Trục giữa dùng asin
    float sinX = 2.0f * (q.w * q.x - q.y * q.z);
    if (std::abs(sinX) >= 1.0f)
        pitch = std::copysign(DirectX::XM_PI / 2.0f, sinX);
    else
        pitch = std::asin(sinX);

    // Yaw (Y) - Dùng atan2
    float sinY = 2.0f * (q.w * q.y + q.z * q.x);
    float cosY = 1.0f - 2.0f * (q.x * q.x + q.y * q.y);
    yaw = std::atan2(sinY, cosY);

    // Roll (Z) - Dùng atan2
    float sinZ = 2.0f * (q.w * q.z + q.x * q.y);
    float cosZ = 1.0f - 2.0f * (q.z * q.z + q.x * q.x);
    roll = std::atan2(sinZ, cosZ);

    return { pitch, yaw, roll };
}

} // namespace Core::Math
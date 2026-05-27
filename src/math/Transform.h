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

inline DirectX::XMFLOAT3 QuatenionToPitchYawRoll(const DirectX::XMFLOAT4& quat)
{
    // X rotation
    float sinX = 2.0f * (quat.w * quat.x + quat.y * quat.z);
    float cosX = 1.0f - 2.0f * (quat.x * quat.x + quat.y * quat.y);
    float x = std::atan2(sinX, cosX);

    // Y rotation
    float sinY = 2.0f * (quat.w * quat.y - quat.z * quat.x);
    float y;

    if (std::abs(sinY) >= 1.0f)
        y = std::copysign(DirectX::XM_PI / 2.0f, sinY);
    else
        y = std::asin(sinY);

    // Z rotation
    float sinZ = 2.0f * (quat.w * quat.z + quat.x * quat.y);
    float cosZ = 1.0f - 2.0f * (quat.y * quat.y + quat.z * quat.z);
    float z = std::atan2(sinZ, cosZ);

    return { x, y, z }; // pitch yaw roll
}

} // namespace Core::Math
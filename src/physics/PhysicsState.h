#pragma once

namespace Core::Physics
{
    
// Bắt buộc align 16 cho SIMD operation
struct alignas(16) PhysicsState
{
    DirectX::XMVECTOR Position;             // x
    DirectX::XMVECTOR Orientation;          // q (Quaternion)
    DirectX::XMVECTOR LinearVelocity;       // v
    DirectX::XMVECTOR SplitLinearVelocity;  // Chống lún
    DirectX::XMVECTOR AngularVelocity;      // w (Vector 3D, magnitude là tốc độ góc)
    DirectX::XMVECTOR SplitAngularVelocity; // Chống lún

    // Helper: Reset về trạng thái nghỉ
    void SetIdentity()
    {
        Position = DirectX::XMVectorZero();
        Orientation = DirectX::XMQuaternionIdentity();
        LinearVelocity = DirectX::XMVectorZero();
        SplitLinearVelocity = DirectX::XMVectorZero();
        AngularVelocity = DirectX::XMVectorZero();
        SplitAngularVelocity = DirectX::XMVectorZero();
    }
};

} // namespace Core::Physics
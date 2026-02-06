#pragma once

#include "PhysicsState.h"
#include "Shape.h"

namespace Core::Physics
{
// Loại hình vật lý
enum class BodyType
{
    Static,     // Môi trường, sàn nhà (Mass = inf, không di chuyển)
    Dynamic,    // Vật thể chịu tác động vật lý đầy đủ
    Kinematic   // Di chuyển theo script/animation, đẩy được Dynamic nhưng không bị đẩy lại
};


// -------------------------------------------------------------------------
// 1. SPECIFICATION (Data Config)
// -------------------------------------------------------------------------
struct RigidBodySpecification
{
    BodyType Type = BodyType::Dynamic;
    Ref<ColliderShape> Collider;
    
    float Mass = 1.0f;
    float Friction = 0.5f;
    float Restitution = 0.0f; // Độ nảy (0 = không nảy, 1 = bảo toàn năng lượng)

    // Vị trí ban đầu
    DirectX::XMFLOAT3 InitialPosition = { 0.0f, 0.0f, 0.0f };
    DirectX::XMFLOAT4 InitialRotation = { 0.0f, 0.0f, 0.0f, 1.0f }; // Quaternion
};



// -------------------------------------------------------------------------
// 2. RUNTIME OBJECT
// Sống trong PhysicsSystem. Tối ưu cho tính toán.
// -------------------------------------------------------------------------
class RigidBody
{
public:
    RigidBody(const RigidBodySpecification& spec);
    ~RigidBody() = default;

    // --- Interaction API ---
    
    // Tác dụng lực tại trọng tâm (Center of Mass) -> Chỉ thay đổi vận tốc dài
    void ApplyForce(DirectX::CXMVECTOR force);
    // Tác dụng lực tại một điểm cụ thể (World Space) -> Gây ra cả Torque
    void ApplyForceAtPosition(DirectX::CXMVECTOR force, DirectX::CXMVECTOR position);
    // Tác dụng momen xoắn trực tiếp
    void ApplyTorque(DirectX::CXMVECTOR torque);

    // Lấy vận tốc tại một điểm
    DirectX::XMVECTOR GetPointVelocity(DirectX::CXMVECTOR worldPoint);
    DirectX::XMVECTOR GetPointSplitVelocity(DirectX::CXMVECTOR worldPoint);
    
    // Áp dụng xung lực tức thời (thay đổi vận tốc ngay lập tức)
    // P: Vector xung lực (Impulse vector = j * normal)
    // pos: Điểm đặt xung lực (World space)
    void ApplyImpulse(DirectX::XMVECTOR impulse, DirectX::XMVECTOR pos);
    void ApplySplitImpulse(DirectX::XMVECTOR impulse, DirectX::XMVECTOR pos);

    // Set vận tốc trực tiếp (Dùng cho gameplay logic, jump, dash)
    void SetLinearVelocity(DirectX::CXMVECTOR v) { m_state.LinearVelocity = v; }
    void SetAngularVelocity(DirectX::CXMVECTOR w) { m_state.AngularVelocity = w; }
    float GetTotalEnergy(float gravity = 9.81f);

    // --- Getters (Dùng cho Editor sync visual) ---
    DirectX::XMVECTOR GetPosition() const { return m_state.Position; }
    DirectX::XMVECTOR GetRotation() const { return m_state.Orientation; }
    
    // Trả về Matrix World Transform để render
    DirectX::XMMATRIX GetWorldTransform() const;

    // --- Properties Read-only ---
    ColliderShape* GetCollider() const { return m_collider.get(); }
    float GetInvMass() const { return m_invMass; }
    float GetFriction() const { return m_friction; }
    float GetRestitution() const { return m_restitution; }
    BodyType GetType() const { return m_type; }
    DirectX::XMMATRIX GetInvInertiaWorld() const;


private:
    // Chỉ PhysicsSystem mới được gọi Recalculate hoặc can thiệp sâu vào State
    friend class PhysicsSystem;

    // void RecalculateMassProperties();
    void UpdateInertiaTensor();
    void UpdateGeometry();

private:
    BodyType m_type;
    PhysicsState m_state;

    Ref<ColliderShape> m_collider;
    AABB m_aabb;
    
    // Mass Properties (Pre-calculated inverse values for performance)
    float m_invMass;
    DirectX::XMMATRIX m_invInertiaLocal;
    
    DirectX::XMVECTOR m_forceAccum;
    DirectX::XMVECTOR m_torqueAccum;

    // Material Properties
    float m_friction;
    float m_restitution;
};

} // namespace Core::Physics
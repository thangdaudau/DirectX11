#include "RigidBody.h"


namespace Core::Physics
{
using namespace DirectX;

RigidBody::RigidBody(const RigidBodySpecification& spec)
    : m_type(spec.Type)
    , m_friction(spec.Friction)
    , m_restitution(spec.Restitution)
    , m_collider(spec.Collider)
{
    m_state.SetIdentity();
    m_state.Position = XMVectorSetW(XMLoadFloat3(&spec.InitialPosition), 1.0f);
    m_state.Orientation = XMLoadFloat4(&spec.InitialRotation);
    m_state.Orientation = XMQuaternionNormalize(m_state.Orientation);

    m_forceAccum = XMVectorZero();
    m_torqueAccum = XMVectorZero();

    // --- Logic Mass ---
    if (m_type == BodyType::Static || m_type == BodyType::Kinematic)
    {
        m_invMass = 0.0f;
        m_invInertiaLocal = DirectX::XMMatrixIdentity() * 0.0f;
    }
    else
    {
        float mass = std::max(spec.Mass, 0.001f);
        m_invMass = 1.0f / mass;

        if (m_collider)
        {
            m_invInertiaLocal = XMMatrixInverse(nullptr, m_collider->ComputeInertia(mass));
        }
        else
        {
            // Fallback nếu không có collider: coi như hạt (point mass) -> Inertia = 0
            m_invInertiaLocal = DirectX::XMMatrixIdentity() * 0.0f; 
        }
    }
    if (m_collider)
    {
        XMMATRIX transform = GetWorldTransform();
        m_aabb = m_collider->ComputeAABB(transform);
    }
    else
    {
        // Không collider -> AABB tại vị trí, size 0
        DirectX::XMStoreFloat3(&m_aabb.Min, m_state.Position);
        DirectX::XMStoreFloat3(&m_aabb.Max, m_state.Position);
    }
}


DirectX::XMMATRIX RigidBody::GetWorldTransform() const
{
    // World = Rotation * Translation
    // Scale không nằm trong RigidBody transform (Physics engine thường coi scale = 1, kích thước nằm ở Shape)
    XMMATRIX R = XMMatrixRotationQuaternion(m_state.Orientation);
    XMMATRIX T = XMMatrixTranslationFromVector(m_state.Position);
    return XMMatrixMultiply(R, T);
}

DirectX::XMMATRIX RigidBody::GetInvInertiaWorld() const
{
    // I_world^-1 = R * I_local^-1 * R^T
    XMMATRIX R = XMMatrixRotationQuaternion(m_state.Orientation);
    XMMATRIX RT = XMMatrixTranspose(R);
    
    return XMMatrixMultiply(XMMatrixMultiply(R, m_invInertiaLocal), RT);
}

// --- Force Application ---

void RigidBody::ApplyForce(DirectX::CXMVECTOR force)
{
    if (m_type != BodyType::Dynamic) return;
    m_forceAccum = XMVectorAdd(m_forceAccum, force);
}

void RigidBody::ApplyForceAtPosition(DirectX::CXMVECTOR force, DirectX::CXMVECTOR position)
{
    if (m_type != BodyType::Dynamic) return;

    ApplyForce(force);

    XMVECTOR r = XMVectorSubtract(position, m_state.Position);
    XMVECTOR torque = XMVector3Cross(r, force);

    ApplyTorque(torque);
}

void RigidBody::ApplyTorque(DirectX::CXMVECTOR torque)
{
    if (m_type != BodyType::Dynamic) return;
    m_torqueAccum += torque;
}

DirectX::XMVECTOR RigidBody::GetPointVelocity(DirectX::CXMVECTOR worldPoint)
{
    return m_state.LinearVelocity + XMVector3Cross(m_state.AngularVelocity, worldPoint - m_state.Position);
}

DirectX::XMVECTOR RigidBody::GetPointSplitVelocity(DirectX::CXMVECTOR worldPoint)
{
    return m_state.SplitLinearVelocity + XMVector3Cross(m_state.SplitAngularVelocity, worldPoint - m_state.Position);
}

void RigidBody::ApplyImpulse(DirectX::XMVECTOR impulse, DirectX::XMVECTOR pos)
{
    if (m_type != BodyType::Dynamic) return;

    // 1. Linear Velocity: v += P * invMass
    m_state.LinearVelocity = XMVectorMultiplyAdd(impulse, XMVectorReplicate(m_invMass), m_state.LinearVelocity);

    // 2. Angular Velocity: w += I^-1 * (r x P)
    XMVECTOR r = XMVectorSubtract(pos, m_state.Position);
    XMVECTOR torqueImpulse = XMVector3Cross(r, impulse);
    
    // Nhân với World Inverse Inertia Tensor
    XMVECTOR angularChange = XMVector3TransformNormal(torqueImpulse, GetInvInertiaWorld());
    m_state.AngularVelocity = XMVectorAdd(m_state.AngularVelocity, angularChange);
}

void RigidBody::ApplySplitImpulse(DirectX::XMVECTOR impulse, DirectX::XMVECTOR pos)
{
    if (m_type != BodyType::Dynamic) return;

    // 1. Linear Velocity: v += P * invMass
    m_state.SplitLinearVelocity = XMVectorMultiplyAdd(impulse, XMVectorReplicate(m_invMass), m_state.SplitLinearVelocity);

    // 2. Angular Velocity: w += I^-1 * (r x P)
    XMVECTOR r = XMVectorSubtract(pos, m_state.Position);
    XMVECTOR torqueImpulse = XMVector3Cross(r, impulse);
    
    // Nhân với World Inverse Inertia Tensor
    XMVECTOR splitAngularChange = XMVector3TransformNormal(torqueImpulse, GetInvInertiaWorld());
    m_state.SplitAngularVelocity = XMVectorAdd(m_state.SplitAngularVelocity, splitAngularChange);
}

float RigidBody::GetTotalEnergy(float gravity)
{
    // 1. Kiểm tra loại body
    if (m_type != BodyType::Dynamic || m_invMass < 1e-5f)
    {
        return 0.0f;
    }

    float mass = 1.0f / m_invMass;

    // ---------------------------------------------------------
    // 2. ĐỘNG NĂNG TỊNH TIẾN (Translational Kinetic Energy)
    // K_t = 0.5 * m * v^2
    // ---------------------------------------------------------
    float vSq = XMVectorGetX(XMVector3LengthSq(m_state.LinearVelocity));
    float keTrans = 0.5f * mass * vSq;

    // ---------------------------------------------------------
    // 3. ĐỘNG NĂNG QUAY (Rotational Kinetic Energy)
    // K_r = 0.5 * w . (I * w)
    // ---------------------------------------------------------
    // Ta cần Inertia World Matrix (I), nhưng class chỉ lưu I^-1.
    // Phải nghịch đảo lại: I = (I^-1)^-1
    
    XMMATRIX invInertiaWorld = GetInvInertiaWorld();
    XMMATRIX inertiaWorld = XMMatrixInverse(nullptr, invInertiaWorld);

    // Angular Momentum (L) = I * w
    XMVECTOR angMomentum = XMVector3TransformNormal(m_state.AngularVelocity, inertiaWorld);
    
    // K_r = 0.5 * Dot(w, L)
    float keRot = 0.5f * XMVectorGetX(XMVector3Dot(m_state.AngularVelocity, angMomentum));

    // ---------------------------------------------------------
    // 4. THẾ NĂNG (Gravitational Potential Energy)
    // U = m * g * h
    // ---------------------------------------------------------
    float h = XMVectorGetY(m_state.Position);
    float pe = mass * gravity * h;

    // Tổng năng lượng cơ học
    return keTrans + keRot + pe;
}

void RigidBody::UpdateInertiaTensor()
{
    // Hàm này có thể dùng để cache kết quả GetInvInertiaWorld() nếu gọi nhiều lần trong frame
    // Hiện tại GetInvInertiaWorld() đang tính on-the-fly nên hàm này có thể để trống hoặc bỏ.
}

void RigidBody::UpdateGeometry()
{
    if (m_collider)
    {
        XMMATRIX transform = GetWorldTransform();
        m_aabb = m_collider->ComputeAABB(transform);
    }
    else
    {
        // Không collider -> AABB tại vị trí, size 0
        DirectX::XMStoreFloat3(&m_aabb.Min, m_state.Position);
        DirectX::XMStoreFloat3(&m_aabb.Max, m_state.Position);
    }
}

} // namespace Core::Physics
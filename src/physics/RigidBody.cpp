#include "RigidBody.h"

namespace Core::Physics
{
//

RigidBody::RigidBody(PxActor *rigidActor, RigidBodyType type)
: m_rigidActor(rigidActor), m_type(type) {}

DirectX::XMFLOAT3 RigidBody::GetPosition() const
{
    CORE_ASSERT(m_type != RigidBodyType::Static);
    PxVec3 pxPos = ((PxRigidDynamic*)m_rigidActor)->getGlobalPose().p;
    return DirectX::XMFLOAT3(pxPos.x, pxPos.y, pxPos.z);
}

DirectX::XMFLOAT4 RigidBody::GetRotation() const
{
    CORE_ASSERT(m_type != RigidBodyType::Static);
    PxQuat pxQuat = ((PxRigidDynamic*)m_rigidActor)->getGlobalPose().q;
    return DirectX::XMFLOAT4(pxQuat.x, pxQuat.y, pxQuat.z, pxQuat.z);
}

RigidBodyType RigidBody::GetType() const
{
    return m_type;
}

} // namespace Core::Physics

#include "RigidBody.h"

namespace Core::Physics
{
//

RigidBodyDynamic::RigidBodyDynamic(PxRigidDynamic *rigidActor, bool isKinematic)
: m_rigidActor(rigidActor), m_isKinematic(isKinematic) {}

DirectX::XMFLOAT3 RigidBodyDynamic::GetPosition()
{
    PxVec3 pxPos = m_rigidActor->getGlobalPose().p;
    return DirectX::XMFLOAT3(pxPos.x, pxPos.y, pxPos.z);
}

DirectX::XMFLOAT4 RigidBodyDynamic::GetRotation()
{
    PxQuat pxQuat = m_rigidActor->getGlobalPose().q;
    return DirectX::XMFLOAT4(pxQuat.x, pxQuat.y, pxQuat.z, pxQuat.z);
}

} // namespace Core::Physics

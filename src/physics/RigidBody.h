#pragma once

#include "Shape.h"


namespace Core::Physics
{
//
using namespace physx;

enum class RigidBodyType
{
    Static, Dynamic, Kinematic
};

struct RigidBodySpec
{
    DirectX::XMFLOAT3 InitialPosition;
    DirectX::XMFLOAT4 InitialRotation;
    RigidBodyType Type;
    Shape* Shape;
    float Mass;
    float StaticFriction;
    float DynamicFriction;
    float Restitution;
};


class RigidBodyDynamic
{
public:
    RigidBodyDynamic(PxRigidDynamic* rigidActor, bool isKinematic);
    DirectX::XMFLOAT3 GetPosition();
    DirectX::XMFLOAT4 GetRotation();

private:
    PxRigidDynamic* m_rigidActor;
    bool m_isKinematic;
};

} // namespace Core::Physics
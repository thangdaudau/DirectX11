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


class RigidBody
{
public:
    RigidBody(PxActor* rigidActor, RigidBodyType type);
    DirectX::XMFLOAT3 GetPosition() const;
    DirectX::XMFLOAT4 GetRotation() const;
    RigidBodyType GetType() const;

private:
    PxActor* m_rigidActor;
    RigidBodyType m_type;
};

} // namespace Core::Physics
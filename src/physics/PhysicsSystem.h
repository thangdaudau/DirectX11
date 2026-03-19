#pragma once

#include "RigidBody.h"

#define PVD_HOST "127.0.0.1"

namespace Core::Physics
{

using namespace physx;

struct PhysicsSetting
{
    float FixedDt = 1 / 60.0f;
};


class PhysicsSystem
{
public:
    PhysicsSystem(const PhysicsSetting& setting);
    ~PhysicsSystem() = default;
    void Init();
    void OnRuntimeStart();
    void OnRuntimeStop();
    void Step(float dt);
    void Cleanup();

    RigidBodyDynamic* CreateRigidBody(const RigidBodySpec& spec);

private:
    PhysicsSetting m_setting;
    float m_accumulator = 0.0f;

    std::deque<RigidBodyDynamic> m_rigidBodyDynamics;

    PxDefaultAllocator          m_allocator;
    PxDefaultErrorCallback      m_errorCallBack;
    PxFoundation*               m_foundation        = nullptr;
    PxPhysics*                  m_physics           = nullptr;
    PxDefaultCpuDispatcher*     m_dispatcher        = nullptr;
    PxScene*                    m_scene             = nullptr;
    PxPvd*                      m_pvd               = nullptr;
};

} // namespace Core::Physics
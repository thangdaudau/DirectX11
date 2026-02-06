#pragma once

#include "RigidBody.h"
#include "Contact.h"

namespace Core::Physics
{
struct PhysicsSettings
{
    DirectX::XMFLOAT3 Gravity = { 0.0f, -9.81f, 0.0f };
    float FixedTimeStep = 1.0f / 60.0f;
    int MaxSubSteps = 5;                // Chống "Spiral of Death" khi lag
};

#ifdef DEBUG

struct ContactDebugData
{
   DirectX::XMFLOAT3 Position;
   DirectX::XMFLOAT3 AVelocityAtPosition;
   DirectX::XMFLOAT3 BVelocityAtPosition;
};

struct VelocityDebugData
{
    DirectX::XMFLOAT3 Position;
    DirectX::XMFLOAT3 LinearVelocity;
    DirectX::XMFLOAT3 AngularVelocity;
};

#endif

class PhysicsSystem
{
public:
    PhysicsSystem(const PhysicsSettings& settings = PhysicsSettings());
    ~PhysicsSystem();

    void OnRuntimeStart();
    void OnRuntimeStop();

    void Simulate(float dt);

    RigidBody* CreateBody(const RigidBodySpecification& spec);
    
    void DestroyBody(RigidBody* body);

    const std::vector<Scope<RigidBody>>& GetBodies() const { return m_bodies; }
    const std::set<ContactManifold>& GetContactManifolds() const { return m_contactManifolds; }

private:
    void IntegrateVelocity(float fixedDt);
    void IntergratePosition(float fixedDt);
    void SolveConstraints(float invDt);
    void DetectCollisions();

private:
    PhysicsSettings m_settings;
    float m_accumulator = 0.0f; // Tích lũy thời gian dư thừa

    std::vector<Scope<RigidBody>> m_bodies;
    
    std::set<ContactManifold> m_contactManifolds;

#ifdef DEBUG
public:
    const std::vector<ContactDebugData>& GetContactDebugData() const { return m_contactDebugData; }
    const std::vector<VelocityDebugData>& GetVelocityDebugData() const { return m_velocityDebugData; }
    void ClearDebugData()
    {
        m_contactDebugData.clear();
        m_velocityDebugData.clear();
    }
private:
    std::vector<ContactDebugData> m_contactDebugData;
    std::vector<VelocityDebugData> m_velocityDebugData;
#endif
};
} // namespace Core::Physics
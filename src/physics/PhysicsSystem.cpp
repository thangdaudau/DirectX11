#include "PhysicsSystem.h"

namespace Core::Physics
{
    

PhysicsSystem::PhysicsSystem(const PhysicsSetting &setting)
: m_setting(setting)
{
    Init();
}

PhysicsSystem::~PhysicsSystem()
{
    Cleanup();
}

void PhysicsSystem::Init()
{
    // PxFoundation cần cái lớp này để khởi tạo mấy bọn cao hơn của SDKs
    m_foundation = PxCreateFoundation(PX_PHYSICS_VERSION, m_allocator, m_errorCallBack);
    if (m_foundation == nullptr)
    {
        CORE_FATAL("PxCreateFoundation failed!");
    }

    bool recordMemoryAllocations = true;
    m_pvd = PxCreatePvd(*m_foundation);
    PxPvdTransport* transport = PxDefaultPvdSocketTransportCreate(PVD_HOST, 5425, 10);
    m_pvd->connect(*transport, PxPvdInstrumentationFlag::eALL);

    m_physics = PxCreatePhysics(PX_PHYSICS_VERSION, *m_foundation, PxTolerancesScale(), recordMemoryAllocations, m_pvd);
    if (m_physics == nullptr)
    {
        CORE_FATAL("PxCreatePhysics failed!");
    }

    if (PxInitExtensions(*m_physics, m_pvd) == false)
    {
        CORE_FATAL("PxInitExtensions failed!");
    }

    PxSceneDesc sceneDesc(m_physics->getTolerancesScale());
    sceneDesc.gravity = PxVec3(0.0f, -9.81f, 0.0f);
    m_dispatcher = PxDefaultCpuDispatcherCreate(2);
    if (m_dispatcher == nullptr)
    {
        CORE_FATAL("PxDefaultCpuDispatcherCreate failed!");
    }
    sceneDesc.cpuDispatcher = m_dispatcher;
    sceneDesc.filterShader = PxDefaultSimulationFilterShader;
    m_scene = m_physics->createScene(sceneDesc);
    if (m_scene == nullptr)
    {
        CORE_FATAL("PxPhysics::createScene failed!");
    }

    PxPvdSceneClient* pvdClient = m_scene->getScenePvdClient();
    if(pvdClient)
	{
		pvdClient->setScenePvdFlag(PxPvdSceneFlag::eTRANSMIT_CONSTRAINTS, true);
		pvdClient->setScenePvdFlag(PxPvdSceneFlag::eTRANSMIT_CONTACTS, true);
		pvdClient->setScenePvdFlag(PxPvdSceneFlag::eTRANSMIT_SCENEQUERIES, true);
	}
}

void PhysicsSystem::Cleanup()
{
    PX_RELEASE(m_scene);
    PX_RELEASE(m_dispatcher);
    PX_RELEASE(m_physics);
    if (m_pvd != nullptr)
    {
        PxPvdTransport* transport = m_pvd->getTransport();
        PX_RELEASE(m_pvd);
        PX_RELEASE(transport);
    }
    PX_RELEASE(m_foundation);
}

void PhysicsSystem::OnRuntimeStart()
{
    m_accumulator = 0.0f;
}

void PhysicsSystem::OnRuntimeStop()
{
    m_rigidBodies.clear();
}

void PhysicsSystem::Step(float dt)
{
    m_accumulator += dt;
    while (m_accumulator >= m_setting.FixedDt)
    {
        m_scene->simulate(m_setting.FixedDt);
        m_scene->fetchResults(true);
        m_accumulator -= m_setting.FixedDt;
    }
}

RigidBody *PhysicsSystem::CreateRigidBody(const RigidBodySpec &spec)
{
    PxVec3 pxPos(spec.InitialPosition.x, spec.InitialPosition.y, spec.InitialPosition.z);
    PxQuat pxQuat(spec.InitialRotation.x, spec.InitialRotation.y, spec.InitialRotation.z, spec.InitialRotation.w);
    PxTransform pxTransform(pxPos, pxQuat);
    PxMaterial* pxMaterial = m_physics->createMaterial(spec.StaticFriction, spec.DynamicFriction, spec.Restitution);
    
    PxTransform relativePose(PxQuat(PxHalfPi, PxVec3(0,0,1)));
    PxActor* actor = nullptr;

    if (spec.Type == RigidBodyType::Static)
    {
        PxRigidStatic* staticActor = m_physics->createRigidStatic(pxTransform);
        PxShape* actorShape = PxRigidActorExt::createExclusiveShape(*staticActor, spec.Shape->GetGeometry(), *pxMaterial);
        pxMaterial->release();
        if (spec.Shape->GetShapeType() == ShapeType::Capsule)
        {
            actorShape->setLocalPose(relativePose);
        }

        actor = staticActor;
    }

    if (spec.Type == RigidBodyType::Dynamic)
    {
        PxRigidDynamic* dynamicActor = m_physics->createRigidDynamic(pxTransform);
        PxShape* actorShape = PxRigidActorExt::createExclusiveShape(*dynamicActor, spec.Shape->GetGeometry(), *pxMaterial);
        pxMaterial->release();
        if (spec.Shape->GetShapeType() == ShapeType::Capsule)
        {
            actorShape->setLocalPose(relativePose);
        }
        PxRigidBodyExt::updateMassAndInertia(*dynamicActor, 1.0f);
        dynamicActor->setMass(spec.Mass);

        actor = dynamicActor;
    }

    if (spec.Type == RigidBodyType::Kinematic)
    {
        PxRigidDynamic* dynamicActor = m_physics->createRigidDynamic(pxTransform);
        PxShape* actorShape = PxRigidActorExt::createExclusiveShape(*dynamicActor, spec.Shape->GetGeometry(), *pxMaterial);
        pxMaterial->release();
        if (spec.Shape->GetShapeType() == ShapeType::Capsule)
        {
            actorShape->setLocalPose(relativePose);
        }
        PxRigidBodyExt::updateMassAndInertia(*dynamicActor, 1.0f);
        dynamicActor->setMass(spec.Mass);
        dynamicActor->setRigidBodyFlag(PxRigidBodyFlag::eKINEMATIC, true);

        actor = dynamicActor;
    }
    
    // actor->userData = ;
    m_scene->addActor(*actor);
    m_rigidBodies.emplace_back(actor, spec.Type);
    
    return &m_rigidBodies.back();
}

} // namespace Core::Physics

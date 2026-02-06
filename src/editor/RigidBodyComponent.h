#pragma once

#include "physics/RigidBody.h"
#include "NodeComponent.h"

namespace Core::Editor
{

class RigidBodyComponent : public NodeComponent
{
public:
    RigidBodyComponent(SceneNode* owner) 
        : NodeComponent(owner)
    {
        // Dùng Ref vì Core Physics cũng sẽ hold cái này
        Shape = CreateRef<Physics::BoxShape>(DirectX::XMFLOAT3{0.5f, 0.5f, 0.5f});
    }

    virtual ~RigidBodyComponent() = default;

    // ==========================================================
    // 1. Authoring Data
    // ==========================================================

    Physics::BodyType Type = Physics::BodyType::Static;
    Ref<Physics::ColliderShape> Shape;

    float Mass = 1.0f;
    float Friction = 0.5f;
    float Restitution = 0.0f; 

    // ==========================================================
    // 2. Runtime Link
    // ==========================================================
    
    // Raw pointer: Chỉ mượn (borrow) từ PhysicsSystem. 
    // Component KHÔNG sở hữu Body này.
    Physics::RigidBody* RuntimeBody = nullptr;

    // ==========================================================
    // 3. Helpers
    // ==========================================================

    Physics::RigidBodySpecification ToSpecification() const
    {
        Physics::RigidBodySpecification spec;
        spec.Type = Type;
        spec.Collider = Shape; 
        
        spec.Mass = Mass;
        spec.Friction = Friction;
        spec.Restitution = Restitution;
        
        // Lưu ý: Pos/Rot sẽ được Scene điền vào sau từ SceneNode::Transform
        return spec;
    }
};
} // namespace Core::Editor
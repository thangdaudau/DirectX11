#pragma once

#include "physics/RigidBody.h"
#include "memory/AssetHandle.h"

namespace Core::Editor
{


// Forward declaration: Báo trước là có class SceneNode tồn tại
class SceneNode;

class NodeComponent
{
public:
    NodeComponent(SceneNode* owner) : m_owner(owner) {};
    virtual ~NodeComponent() = default;
    
    SceneNode* GetOwner() const { return m_owner; }

protected:
    SceneNode* m_owner = nullptr;
};

enum class LightType
{
    Directional,
    Point,
    Spot
};
class LightComponent : public NodeComponent
{
public:
    LightComponent(SceneNode* owner) : NodeComponent(owner) {}

    DirectX::XMFLOAT3 Position  = { 0, 0, 0 };
    float Range                 = 50.0f;                            // Point Light Range (Dùng cho attenuation)
    
    DirectX::XMFLOAT3 Direction = { 0, -1, 0 };                     // Directional Light Dir / Spot Dir
    float Intensity             = 1.0f;
    
    DirectX::XMFLOAT3 Color     = { 1, 0.9f, 0.8f };
    LightType Type              = LightType::Directional;           // 0: Directional, 1: Point, 2: Spot

    float CutOff                = 0.91f;                            // 25 degrees
    float OuterCutOff           = 0.82f;                            // 31 degrees

    uint32_t IsDefaultAttenuation = 1;
    float Constant              = 1.0f;
    float Linear                = 0.0f;
    float Quadratic             = 0.0f;

    // Editor-only
    bool Selected = false;
    bool Visible = true;
    float GizmoScale = 1.0f;
};


// Component này chỉ đơn thuần lưu trữ ID của Mesh và Material
class MeshRendererComponent : public NodeComponent
{
public:
    MeshRendererComponent(SceneNode* owner) : NodeComponent(owner) {}

    AssetHandle MeshHandle = AssetHandle_None;
    AssetHandle MaterialHandle = AssetHandle_None;
    
    bool IsVisible = true;
};


class RigidBodyComponent : public NodeComponent
{
public:
    RigidBodyComponent(SceneNode* owner) : NodeComponent(owner) {}

    virtual ~RigidBodyComponent() = default;

    // ==========================================================
    // 1. Authoring Data
    // ==========================================================

    Physics::RigidBodyType Type = Physics::RigidBodyType::Static;
    Scope<Physics::Shape> Shape;
    float Mass                  = 1.0f;
    float StaticFriction        = 0.5f;
    float DynamicFriction       = 0.5f;
    float Restitution           = 0.6f;

    // ==========================================================
    // 2. Runtime Link
    // ==========================================================
    
    Physics::RigidBodyDynamic* RuntimeBodyDynamic = nullptr;

};

} // namespace Core::Editor
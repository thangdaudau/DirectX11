#pragma once

#include "physics/RigidBody.h"
#include "asset/AssetHandle.h"
#include "render/Light.h"

namespace Core
{
//

struct IDComponent
{
    UUID ID;
    IDComponent() = default;
    IDComponent(UUID id) : ID(id) {}
};

struct TagComponent
{
    std::string Name;
};

struct TransformComponent
{
    DirectX::XMMATRIX WorldMatrixCache      = DirectX::XMMatrixIdentity();
    DirectX::XMFLOAT3 Position              = { 0.0f, 0.0f, 0.0f };
    DirectX::XMFLOAT4 QuaternionRotation    = { 0.0f, 0.0f, 0.0f, 1.0f };
    DirectX::XMFLOAT3 Scale                 = { 1.0f, 1.0f, 1.0f };
};

// !!! Cảnh báo, cần phải đồng bộ LightComponent::Data::Position với TransformComponent::Position
struct LightComponent
{
    LightData Data;
};


// Component này chỉ đơn thuần lưu trữ ID của Mesh và Material
struct MeshRendererComponent
{
    AssetHandle MeshHandle = AssetHandle_None;
    AssetHandle MaterialHandle = AssetHandle_None;
    
    bool IsVisible = true;
};


struct RigidBodyComponent
{
    // Authoring Data
    Physics::RigidBodyType Type = Physics::RigidBodyType::Kinematic;
    std::unique_ptr<Physics::Shape> Shape;
    float Mass                  = 1.0f;
    float StaticFriction        = 0.5f;
    float DynamicFriction       = 0.5f;
    float Restitution           = 0.6f;

    // Runtime Link
    Physics::RigidBody* RuntimeBody = nullptr;
};

} // namespace Core::Editor
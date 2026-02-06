#pragma once

#include "AABB.h"

namespace Core::Physics
{
enum class ShapeType
{
    Box,
    Sphere,
    Plane // Thêm Plane để làm sàn nhà chuẩn (vô hạn)
};

// Base Class cho mọi Collider
struct ColliderShape
{
    ShapeType Type;

    ColliderShape(ShapeType type) : Type(type) {}
    virtual ~ColliderShape() = default;

    // Tính tensor quán tính cục bộ (Local Inertia Tensor)
    // I_local là ma trận đường chéo
    virtual DirectX::XMMATRIX ComputeInertia(float mass) const = 0;
    virtual AABB ComputeAABB(DirectX::CXMMATRIX transform) const = 0;
};

// -----------------------------------------------------------------------

struct BoxShape : public ColliderShape
{
    DirectX::XMFLOAT3 HalfExtents; // Nửa cạnh: Width/2, Height/2, Depth/2

    BoxShape(const DirectX::XMFLOAT3& halfExtents) 
        : ColliderShape(ShapeType::Box), HalfExtents(halfExtents) 
    {}

    DirectX::XMMATRIX ComputeInertia(float mass) const override
    {
        // I = (m/3) * (h^2 + d^2)
        float ex = HalfExtents.x;
        float ey = HalfExtents.y;
        float ez = HalfExtents.z;

        float factor = (1.0f / 3.0f) * mass;
        float Ixx = factor * (ey * ey + ez * ez);
        float Iyy = factor * (ex * ex + ez * ez);
        float Izz = factor * (ex * ex + ey * ey);

        return DirectX::XMMatrixScaling(Ixx, Iyy, Izz);
    }

    AABB ComputeAABB(DirectX::CXMMATRIX transform) const override
    {
        using namespace DirectX;

        // 1. Lấy tâm mới (Translation)
        XMVECTOR center = transform.r[3];

        // 2. Lấy 3 trục cơ sở của ma trận quay (Right, Up, Forward)
        XMVECTOR right = transform.r[0];
        XMVECTOR up    = transform.r[1];
        XMVECTOR forward = transform.r[2];

        // 3. Tính kích thước hình chiếu (Projection Interval)
        // NewExtentX = |dot(Right, X)| * eX + |dot(Up, X)| * eY + ...
        // Công thức nhanh: e_new = |M_row0|*e.x + |M_row1|*e.y + |M_row2|*e.z
        
        XMVECTOR extents = DirectX::XMLoadFloat3(&HalfExtents);
        XMVECTOR ex = XMVectorSplatX(extents);
        XMVECTOR ey = XMVectorSplatY(extents);
        XMVECTOR ez = XMVectorSplatZ(extents);

        XMVECTOR newExtent = XMVectorZero();
        newExtent = XMVectorAdd(newExtent, XMVectorMultiply(XMVectorAbs(right), ex));
        newExtent = XMVectorAdd(newExtent, XMVectorMultiply(XMVectorAbs(up), ey));
        newExtent = XMVectorAdd(newExtent, XMVectorMultiply(XMVectorAbs(forward), ez));

        // 4. Tạo Min/Max
        AABB aabb;
        DirectX::XMStoreFloat3(&aabb.Min, XMVectorSubtract(center, newExtent));
        DirectX::XMStoreFloat3(&aabb.Max, XMVectorAdd(center, newExtent));
        return aabb;
    }
};

struct SphereShape : public ColliderShape
{
    float Radius;

    SphereShape(float radius) 
        : ColliderShape(ShapeType::Sphere), Radius(radius) 
    {}

    DirectX::XMMATRIX ComputeInertia(float mass) const override
    {
        // I = (2/5) * m * r^2
        float I = 0.4f * mass * Radius * Radius;
        return DirectX::XMMatrixScaling(I, I, I);
    }
    AABB ComputeAABB(const DirectX::FXMMATRIX& transform) const override
    {
        using namespace DirectX;
        XMVECTOR center = transform.r[3];
        XMVECTOR r = DirectX::XMVectorReplicate(Radius);

        AABB aabb;
        DirectX::XMStoreFloat3(&aabb.Min, XMVectorSubtract(center, r));
        DirectX::XMStoreFloat3(&aabb.Max, XMVectorAdd(center, r));
        return aabb;
    }
};

struct PlaneShape : public ColliderShape
{
    // Plane mặc định: Normal (0,1,0), Distance 0.
    // Thực tế Plane thường là Static Body (Mass = 0) nên Inertia không quan trọng.
    
    PlaneShape() : ColliderShape(ShapeType::Plane) {}

    DirectX::XMMATRIX ComputeInertia(float mass) const override
    {
        return DirectX::XMMatrixIdentity() * 0.0f; 
    }
    AABB ComputeAABB(const DirectX::FXMMATRIX& transform) const override
    {
        return AABB(
            {-FLT_MAX, -FLT_MAX, -FLT_MAX}, 
            {FLT_MAX, FLT_MAX, FLT_MAX}
        );
    }
};
} // namespace Core::Physics
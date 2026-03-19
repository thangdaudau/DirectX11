#pragma once

namespace Core::Physics
{
//
using namespace physx;

enum class ShapeType
{
    Box, Sphere, Capsule, Plane, Convex
};


struct Shape
{
    virtual ~Shape() = default;
    virtual ShapeType GetShapeType() const = 0;
    virtual const PxGeometry& GetGeometry() = 0;
};

struct BoxShape : public Shape
{
    float HalfExtentsX;
    float HalfExtentsY;
    float HalfExtentsZ;
    PxBoxGeometry Geometry;

    virtual ShapeType GetShapeType() const override { return ShapeType::Box; }
    virtual const PxGeometry& GetGeometry() override
    {
        Geometry = PxBoxGeometry(HalfExtentsX, HalfExtentsY, HalfExtentsZ);
        return Geometry;
    }
};

struct SphereShape : public Shape
{
    float Radius;
    PxSphereGeometry Geometry;

    virtual ShapeType GetShapeType() const override { return ShapeType::Sphere; }
    virtual const PxGeometry& GetGeometry() override
    {
        Geometry = PxSphereGeometry(Radius);
        return Geometry;
    }
};


struct CapsuleShape : public Shape
{
    float Radius;
    float HalfHeight;
    PxCapsuleGeometry Geometry;
    
    virtual ShapeType GetShapeType() const override { return ShapeType::Capsule; }
    virtual const PxGeometry& GetGeometry() override
    {
        Geometry = PxCapsuleGeometry(Radius, HalfHeight);
    }
};

struct PlaneShape : public Shape
{
    PxPlaneGeometry Geometry;

    virtual ShapeType GetShapeType() const override { return ShapeType::Plane; }
    virtual const PxGeometry& GetGeometry() override
    {
        Geometry = PxPlaneGeometry();
        return Geometry;
    }
};

} // namespace Core::Physics

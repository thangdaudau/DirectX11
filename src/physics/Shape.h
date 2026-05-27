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
    
    ShapeType GetShapeType() const override { return ShapeType::Box; }
    const PxGeometry& GetGeometry() override
    {
        Geometry = PxBoxGeometry(HalfExtentsX, HalfExtentsY, HalfExtentsZ);
        return Geometry;
    }
private:
    PxBoxGeometry Geometry;
};

struct SphereShape : public Shape
{
    float Radius;
    
    ShapeType GetShapeType() const override { return ShapeType::Sphere; }
    const PxGeometry& GetGeometry() override
    {
        Geometry = PxSphereGeometry(Radius);
        return Geometry;
    }
private:
    PxSphereGeometry Geometry;
};


struct CapsuleShape : public Shape
{
    float Radius;
    float HalfHeight;
    
    ShapeType GetShapeType() const override { return ShapeType::Capsule; }
    const PxGeometry& GetGeometry() override
    {
        Geometry = PxCapsuleGeometry(Radius, HalfHeight);
    }
private:
    PxCapsuleGeometry Geometry;
};

struct PlaneShape : public Shape
{
    ShapeType GetShapeType() const override { return ShapeType::Plane; }
    const PxGeometry& GetGeometry() override
    {
        Geometry = PxPlaneGeometry();
        return Geometry;
    }
private:
    PxPlaneGeometry Geometry;
};

} // namespace Core::Physics

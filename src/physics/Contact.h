#pragma once

#include "RigidBody.h"

namespace Core::Physics
{
//
enum class ContactType
{
    VertexFace,
    EdgeEdge
};

union ContactID
{
    // Cấu trúc 32-bit: Đủ nhỏ để so sánh chỉ bằng 1 phép toán int
    struct 
    {
        uint8_t IndexA;  // Index của edge/face trên Body A
        uint8_t IndexB;  // Index của edge/face trên Body B
        uint8_t TypeA;   // 0: Vertex, 1: Edge, 2: Face
        uint8_t TypeB;   // ...
    } Features;
    
    uint32_t Key;
};

struct alignas(16) Contact
{
    DirectX::XMVECTOR Position;     // Vị trí va chạm
    DirectX::XMVECTOR Normal;       // Pháp tuyến đơn vị, hướng A -> B
    float Penetration;              // Độ lún
    
    // Tích lũy mỗi frame
    float NormalImpulseAccum    = 0.0f;
    float Tangent1ImpulseAccum  = 0.0f;
    float Tangent2ImpulseAccum  = 0.0f;

    ContactID Id;
};

struct ContactManifold
{
    RigidBody* BodyA = nullptr;
    RigidBody* BodyB = nullptr;
    std::vector<Contact> Contacts;
    bool operator<(const ContactManifold& other) const 
    {
        return BodyA < other.BodyA || (BodyA == other.BodyA && BodyB < other.BodyB);
    }
};

} // namespace Core::Physics

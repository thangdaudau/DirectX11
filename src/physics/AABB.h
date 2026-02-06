#pragma once

namespace Core::Physics
{
//
struct AABB
{
    DirectX::XMFLOAT3 Min;
    DirectX::XMFLOAT3 Max;

    AABB() 
        : Min(FLT_MAX, FLT_MAX, FLT_MAX)
        , Max(-FLT_MAX, -FLT_MAX, -FLT_MAX) 
    {}

    AABB(const DirectX::XMFLOAT3& min, const DirectX::XMFLOAT3& max)
        : Min(min), Max(max)
    {}

    // Kiểm tra chồng lấn (Overlap) giữa 2 AABB
    // Logic: Chỉ cần tách nhau ở 1 trục là không va chạm
    static bool Intersect(const AABB& a, const AABB& b)
    {
        if (a.Max.x < b.Min.x || a.Min.x > b.Max.x) return false;
        if (a.Max.y < b.Min.y || a.Min.y > b.Max.y) return false;
        if (a.Max.z < b.Min.z || a.Min.z > b.Max.z) return false;
        return true;
    }

    // Lấy tâm AABB
    DirectX::XMVECTOR GetCenter() const
    {
        return DirectX::XMVectorScale(
            DirectX::XMVectorAdd(DirectX::XMLoadFloat3(&Min), DirectX::XMLoadFloat3(&Max)), 
            0.5f
        );
    }

    // Lấy kích thước (Extents)
    DirectX::XMVECTOR GetExtents() const
    {
            return DirectX::XMVectorScale(
            DirectX::XMVectorSubtract(DirectX::XMLoadFloat3(&Max), DirectX::XMLoadFloat3(&Min)), 
            0.5f
        );
    }
};

} // namespace Core::Physics
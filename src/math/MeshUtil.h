#pragma once

namespace Core
{

template<typename T>
concept VertexWithNormal = requires(T a) {
    { a.Position } -> std::convertible_to<DirectX::XMFLOAT3>;
    { a.Normal }   -> std::convertible_to<DirectX::XMFLOAT3>;
};

template<VertexWithNormal T>
inline std::vector<T> CalculateFlatNormals(const std::vector<T>& inVertices, const std::vector<uint32_t>& inIndices)
{
    std::vector<T> outVertices;
    outVertices.reserve(inIndices.size()); // Số đỉnh mới = Số lượng index

    for (size_t i = 0; i < inIndices.size(); i += 3)
    {
        // Lấy 3 đỉnh gốc
        T v0 = inVertices[inIndices[i]];
        T v1 = inVertices[inIndices[i + 1]];
        T v2 = inVertices[inIndices[i + 2]];

        DirectX::XMVECTOR p0 = DirectX::XMLoadFloat3(&v0.Position);
        DirectX::XMVECTOR p1 = DirectX::XMLoadFloat3(&v1.Position);
        DirectX::XMVECTOR p2 = DirectX::XMLoadFloat3(&v2.Position);

        DirectX::XMVECTOR edge1 = p1 - p0;
        DirectX::XMVECTOR edge2 = p2 - p0;
        DirectX::XMVECTOR faceNormal = DirectX::XMVector3Normalize(DirectX::XMVector3Cross(edge1, edge2));

        DirectX::XMStoreFloat3(&v0.Normal, faceNormal);
        DirectX::XMStoreFloat3(&v1.Normal, faceNormal);
        DirectX::XMStoreFloat3(&v2.Normal, faceNormal);

        // Đẩy vào mảng đích
        outVertices.push_back(v0);
        outVertices.push_back(v1);
        outVertices.push_back(v2);
    }

    return outVertices;
}

template<VertexWithNormal T>
inline void CalculateSmoothNormals(std::vector<T>& vertices, const std::vector<uint32_t>& indices)
{
    // B1. Reset Normal về 0
    for (auto& v : vertices) {
        v.Normal = { 0.0f, 0.0f, 0.0f };
    }

    // B2. Cộng dồn Normal các mặt
    for (size_t i = 0; i < indices.size(); i += 3)
    {
        uint32_t i0 = indices[i];
        uint32_t i1 = indices[i + 1];
        uint32_t i2 = indices[i + 2];

        DirectX::XMVECTOR p0 = DirectX::XMLoadFloat3(&vertices[i0].Position);
        DirectX::XMVECTOR p1 = DirectX::XMLoadFloat3(&vertices[i1].Position);
        DirectX::XMVECTOR p2 = DirectX::XMLoadFloat3(&vertices[i2].Position);

        DirectX::XMVECTOR faceNormal = DirectX::XMVector3Cross(p1 - p0, p2 - p0);

        // Cộng dồn vào đỉnh
        DirectX::XMVECTOR n0 = DirectX::XMLoadFloat3(&vertices[i0].Normal);
        DirectX::XMVECTOR n1 = DirectX::XMLoadFloat3(&vertices[i1].Normal);
        DirectX::XMVECTOR n2 = DirectX::XMLoadFloat3(&vertices[i2].Normal);

        DirectX::XMStoreFloat3(&vertices[i0].Normal, n0 + faceNormal);
        DirectX::XMStoreFloat3(&vertices[i1].Normal, n1 + faceNormal);
        DirectX::XMStoreFloat3(&vertices[i2].Normal, n2 + faceNormal);
    }

    // B3. Normalize lại lần cuối
    for (auto& v : vertices) {
        DirectX::XMVECTOR n = DirectX::XMLoadFloat3(&v.Normal);
        DirectX::XMStoreFloat3(&v.Normal, DirectX::XMVector3Normalize(n));
    }
}

} // namespace Core::Util
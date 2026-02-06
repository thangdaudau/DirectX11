#pragma once

namespace Core::VertexType
{

// 1. Dùng cho Debug / UI / 2D
struct VertexPosColor
{
DirectX::XMFLOAT3 Position;
DirectX::XMFLOAT4 Color;
};

struct VertexPosNormColor
{
DirectX::XMFLOAT3 Position;
DirectX::XMFLOAT3 Normal;
DirectX::XMFLOAT4 Color;
};

// 2. Chuẩn cho Mesh 3D cơ bản (Phong Lighting)
struct VertexPosNormUV
{
DirectX::XMFLOAT3 Position;
DirectX::XMFLOAT3 Normal;
DirectX::XMFLOAT2 TexCoord;
};

// 3. Chuẩn cho Normal Mapping (PBR sau này)
struct VertexPosNormTanUV
{
DirectX::XMFLOAT3 Position;
DirectX::XMFLOAT3 Normal;
DirectX::XMFLOAT3 Tangent;
DirectX::XMFLOAT2 TexCoord;
};

} //namespace Core::VertexType
#pragma once

namespace Core::VertexType
{

// Dùng cho Debug / UI / 2D
struct VertexPosColor
{
DirectX::XMFLOAT3 Position;
DirectX::XMFLOAT4 Color;
};

// Dùng cho Debug / UI / 2D
struct VertexPosNormColor
{
DirectX::XMFLOAT3 Position;
DirectX::XMFLOAT3 Normal;
DirectX::XMFLOAT4 Color;
};

// Chuẩn cho Mesh 3D cơ bản (Phong Lighting)
struct VertexPosNormUV
{
DirectX::XMFLOAT3 Position;
DirectX::XMFLOAT3 Normal;
DirectX::XMFLOAT2 TexCoord;
};

// Chuẩn cho Normal Mapping (PBR sau này)
struct VertexPosNormTanUV
{
DirectX::XMFLOAT3 Position;
DirectX::XMFLOAT3 Normal;
DirectX::XMFLOAT3 Tangent;
DirectX::XMFLOAT2 TexCoord;
};

} //namespace Core::VertexType
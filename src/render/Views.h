#pragma once

#include "FrameBuffer.h"
#include "Light.h"

namespace Core
{

struct CameraData
{
    DirectX::XMMATRIX View;
    DirectX::XMMATRIX Projection;
    DirectX::XMFLOAT3 Position;
};

// Chỉ chứa thông tin "Nhìn thế nào" và "Vẽ vào đâu"
struct RenderView
{
    CameraData Camera;
    std::vector<Core::LightData> Lights;
    FrameBuffer* TargetBuffer;
};

} // namespace Core
#pragma once

#include "NodeComponent.h"
#include "memory/AssetHandle.h"

namespace Core::Editor
{

// Component này chỉ đơn thuần lưu trữ ID của Mesh và Material
class MeshComponent : public NodeComponent
{
public:
    MeshComponent(SceneNode* owner) : NodeComponent(owner) {}

    AssetHandle MeshHandle = AssetHandle_None;
    AssetHandle MaterialHandle = AssetHandle_None;
    
    bool IsVisible = true;
};

} // namespace Core::Editor
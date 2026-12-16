#pragma once

#include "Shader.h"
#include "Buffer.h"

namespace Core
{

// Pipeline own vertex shader, pixel shader, inputlayout
class Pipeline
{
public:
    Pipeline(
        Direct3D* direct3D,
        VertexShader* vertexShader,
        PixelShader* pixelShader,
        std::unique_ptr<InputLayout>&& inputLayout,
        D3D11_PRIMITIVE_TOPOLOGY topology);

    void Bind() const;

private:
    Direct3D* m_direct3D;
    VertexShader* m_vertexShader;
    PixelShader* m_pixelShader;
    std::unique_ptr<InputLayout> m_inputLayout;
    D3D11_PRIMITIVE_TOPOLOGY m_topology;
};
} // namespace Core

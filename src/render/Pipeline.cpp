#include "Pipeline.h"

namespace Core
{
    
Pipeline::Pipeline(
    Direct3D* direct3D,
    VertexShader* vertexShader,
    PixelShader* pixelShader,
    std::unique_ptr<InputLayout>&& inputLayout,
    D3D11_PRIMITIVE_TOPOLOGY topology)
:   m_direct3D(direct3D),
    m_vertexShader(vertexShader),
    m_pixelShader(pixelShader),
    m_inputLayout(std::move(inputLayout)),
    m_topology(topology)
{
}

void Pipeline::Bind() const
{
    auto context = m_direct3D->GetContext();
    context->VSSetShader(m_vertexShader->GetShader(), nullptr, 0);
    context->PSSetShader(m_pixelShader->GetShader(), nullptr, 0);
    context->IASetInputLayout(m_inputLayout->GetLayout());
    context->IASetPrimitiveTopology(m_topology);
}

} // namespace Core

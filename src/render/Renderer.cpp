#include "Renderer.h"
#include "resource/Mesh.h"
#include "resource/Material.h"
#include "Light.h"


namespace Core
{

Renderer::Renderer(Direct3D *direct3D)
: m_direct3D(direct3D)
{
    // Khởi tạo các Buffer dùng chung 1 lần duy nhất tại Backend
    m_perFrameBuffer = CreateScope<ConstantBuffer<PerFrameData>>(direct3D);
    m_perObjectBuffer = CreateScope<ConstantBuffer<PerObjectData>>(direct3D);
    m_materialBuffer = CreateScope<ConstantBuffer<MaterialData>>(direct3D);
    m_lightingBuffer = CreateScope<ConstantBuffer<LightingBufferData>>(direct3D);

#ifdef DEBUG

    m_debugBuffer = CreateScope<VertexBuffer>(direct3D, nullptr, 
                    MAX_DEBUG_VERTS, 
                    (uint32_t)sizeof(DebugVertex),
                    D3D11_USAGE_DYNAMIC);
    m_debugVS = CreateScope<VertexShader>(direct3D, L"../../assets/Shaders/VertexShaderBasic.hlsl");
    m_debugPS = CreateScope<PixelShader>(direct3D, L"../../assets/Shaders/PixelShaderBasic.hlsl");
    m_debugInputLayout = CreateScope<InputLayout>(direct3D, m_debugVS->GetBlob(), m_debugVS->GetInputLayoutDesc());
    
#endif
}

Renderer::~Renderer()
{
    // Buffer tự hủy nhờ Scope
}

void Renderer::BeginFrame(float clearColor[4])
{
    m_direct3D->BindBackBuffer();
    m_direct3D->GetContext()->ClearRenderTargetView(m_direct3D->GetRTV(), clearColor);
    if (m_direct3D->GetDSV())
        m_direct3D->GetContext()->ClearDepthStencilView(m_direct3D->GetDSV(), D3D11_CLEAR_DEPTH | D3D11_CLEAR_STENCIL, 1.0f, 0);
}

void Renderer::EndFrame(bool vsync)
{
    m_direct3D->Present(vsync);
}

void Renderer::SubmitFrameData(const DirectX::XMMATRIX& viewMatrix, const DirectX::XMMATRIX& projMatrix)
{
    PerFrameData frameData;
    
    // Backend chịu trách nhiệm convert data cho đúng chuẩn API (Transpose cho HLSL)
    frameData.View = DirectX::XMMatrixTranspose(viewMatrix);
    frameData.Projection = DirectX::XMMatrixTranspose(projMatrix);

    m_perFrameBuffer->Update(frameData);
    m_perFrameBuffer->BindVS(0);
}

void Renderer::SubmitLighting(const std::vector<LightData> &lights, const DirectX::XMFLOAT3 &cameraPos)
{
    LightingBufferData data;
    
    size_t count = std::min(lights.size(), (size_t)MAX_LIGHTS);
    for (size_t i = 0; i < count; i++)
    {
        data.Lights[i] = lights[i];
        if (lights[i].IsDefaultAttenuation) {
            ApplyDefaultAttenuation(data.Lights[i]);
        }
    }
    // Set Metadata
    data.LightCount = (uint32_t)count;
    data.CameraPos = cameraPos;

    m_lightingBuffer->Update(data);
    m_lightingBuffer->BindPS(1);
}

void Renderer::Submit(const DrawCommand &cmd)
{
    m_drawCommands.push_back(cmd);
}

void Renderer::Flush()
{
    Pipeline* currentPipeline = nullptr;
    for (const auto& cmd : m_drawCommands)
    {
        Pipeline* pipeline = GetOrCreatePipeline(cmd.VertexShaderPtr, cmd.PixelShaderPtr);

        if (pipeline != currentPipeline)
        {
            pipeline->Bind();
            currentPipeline = pipeline;
        }

        m_materialBuffer->Update(cmd.MatetrialPtr->GetData());
        m_materialBuffer->BindPS(0);

        PerObjectData objectData;
        objectData.WorldNormal = DirectX::XMMatrixInverse(nullptr, cmd.WorldTransform);
        objectData.World = DirectX::XMMatrixTranspose(cmd.WorldTransform);
        m_perObjectBuffer->Update(objectData);
        m_perObjectBuffer->BindVS(1);

        cmd.MeshPtr->GetVertexBuffer()->Bind(0);
        if (cmd.MeshPtr->HasIndexBuffer()) {
            cmd.MeshPtr->GetIndexBuffer()->Bind();
            m_direct3D->GetContext()->DrawIndexed(cmd.MeshPtr->GetIndexBuffer()->GetIndexCount(), 0, 0);
        } else {
            m_direct3D->GetContext()->Draw(cmd.MeshPtr->GetVertexBuffer()->GetVertexCount(), 0);
        }
    }
    m_drawCommands.clear();
}

Pipeline* Renderer::GetOrCreatePipeline(VertexShader* vs, PixelShader* ps)
{
    PipelineKey key = { vs, ps };

    // Tìm trong cache
    auto it = m_pipelineCache.find(key);
    if (it != m_pipelineCache.end()) {
        return it->second.get();
    }

    auto inputLayout = CreateScope<InputLayout>(
        m_direct3D, 
        vs->GetBlob(), 
        vs->GetInputLayoutDesc() 
    );
    auto pipeline = CreateScope<Pipeline>(
        m_direct3D,
        vs,
        ps,
        std::move(inputLayout),
        D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST
    );

    Pipeline* ptr = pipeline.get();
    m_pipelineCache[key] = std::move(pipeline);
    
    return ptr;
}


#ifdef DEBUG

void Renderer::SubmitDebugPoint(DirectX::XMFLOAT3 pos, DirectX::XMFLOAT4 color)
{
    m_debugPoints.emplace_back(pos, color);
}

void Renderer::SubmitDebugLine(DirectX::XMFLOAT3 a, DirectX::XMFLOAT3 b, DirectX::XMFLOAT4 color)
{
    m_debugLines.emplace_back(a, color);
    m_debugLines.emplace_back(b, color);
}

void Renderer::FlushDebug()
{
    auto context = m_direct3D->GetContext();
    context->VSSetShader(m_debugVS->GetShader(), nullptr, 0);
    context->PSSetShader(m_debugPS->GetShader(), nullptr, 0);
    context->IASetInputLayout(m_debugInputLayout->GetLayout());
    {
        context->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_POINTLIST);
        m_debugBuffer->Update(m_debugPoints.data(), (uint32_t)m_debugPoints.size());
        m_debugBuffer->Bind(0);
        context->Draw((uint32_t)m_debugPoints.size(), 0);
        m_debugPoints.clear();
    }
    {
        context->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_LINELIST);
        m_debugBuffer->Update(m_debugLines.data(), (uint32_t)m_debugLines.size());
        m_debugBuffer->Bind(0);
        context->Draw((uint32_t)m_debugLines.size(), 0);
        m_debugLines.clear();
    }
}

#endif

} // namespace Core
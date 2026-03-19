#pragma once

#include "Shader.h"
#include "Buffer.h"
#include "Pipeline.h"

namespace Core
{

struct PerFrameData // Vertex Shader slot 0
{
    DirectX::XMMATRIX View;
    DirectX::XMMATRIX Projection;
};
struct PerObjectData // Vertex Shader slot 1
{
    DirectX::XMMATRIX World;
    DirectX::XMMATRIX WorldNormal;
};

class Mesh;
class Material;
struct MaterialData;        // Pixel Shader slot 0
struct LightData;
struct LightingBufferData;  // Pixel Shader slot 1

struct PipelineKey
{
    VertexShader* VS = nullptr;
    PixelShader* PS = nullptr;
    // Sau này thêm: BlendState*, RasterizerState*...

    bool operator<(const PipelineKey& other) const {
        if (VS != other.VS) return VS < other.VS;
        return PS < other.PS;
    }
};

struct DrawCommand
{
    DirectX::XMMATRIX WorldTransform;
    Mesh* MeshPtr = nullptr;
    Material* MatetrialPtr = nullptr;
    VertexShader* VertexShaderPtr = nullptr;
    PixelShader* PixelShaderPtr = nullptr;
};

class Renderer
{
public:
    Renderer(Direct3D* direct3D);
    ~Renderer();

    void BeginFrame(float clearColor[4]);
    void EndFrame(bool vsync);

    void SubmitFrameData(const DirectX::XMMATRIX& viewMatrix, const DirectX::XMMATRIX& projMatrix);
    void SubmitLighting(const std::vector<LightData>& lights, const DirectX::XMFLOAT3& cameraPos);

    void Submit(const DrawCommand& cmd);
    void Flush();

private:
    Pipeline* GetOrCreatePipeline(VertexShader* vs, PixelShader* ps);

private:
    Direct3D* m_direct3D = nullptr;
    std::vector<DrawCommand> m_drawCommands;

    // Renderer sở hữu toàn bộ tài nguyên dùng chung
    Scope<ConstantBuffer<PerFrameData>> m_perFrameBuffer;       // Slot b0 (VS)
    Scope<ConstantBuffer<PerObjectData>> m_perObjectBuffer;     // Slot b1 (VS)
    
    Scope<ConstantBuffer<MaterialData>> m_materialBuffer;       // Slot b0 (PS)
    Scope<ConstantBuffer<LightingBufferData>> m_lightingBuffer; // Slot b1 (PS)

    std::map<PipelineKey, Scope<Pipeline>> m_pipelineCache;

#ifdef DEBUG

public:
    static constexpr uint32_t MAX_DEBUG_VERTS = 10000;
    struct DebugVertex
    {
        DirectX::XMFLOAT3 Position;
        DirectX::XMFLOAT4 Color;
    };

    void SubmitDebugPoint(DirectX::XMFLOAT3 pos, DirectX::XMFLOAT4 color);
    void SubmitDebugLine(DirectX::XMFLOAT3 a, DirectX::XMFLOAT3 b, DirectX::XMFLOAT4 color);
    void FlushDebug();
private:
    std::vector<DebugVertex> m_debugPoints;
    std::vector<DebugVertex> m_debugLines;
    Scope<VertexBuffer> m_debugBuffer;
    Scope<VertexShader> m_debugVS;
    Scope<PixelShader> m_debugPS;
    Scope<InputLayout> m_debugInputLayout;

#endif
};

} // namespace Core
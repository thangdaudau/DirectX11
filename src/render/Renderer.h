#pragma once

#include "Shader.h"
#include "Buffer.h"
#include "Pipeline.h"

namespace Core
{

// Constant buffer slot
enum VSDataSlot {
    PerFrameDataSlot = 0,
    PerObjectDataSlot = 1,
};

enum PSDataSlot {
    MarterialDataSlot = 0,
    LightingBufferDataSlot = 1,
    PerEntityDataSlot = 13,
};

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
struct LightData;

struct MaterialData;        // Pixel Shader slot 0
struct LightingBufferData;  // Pixel Shader slot 1
struct PerEntityData        // Pixel Shader slot 13
{
    int entityId;
    float _pad[3];
};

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
    VertexBuffer* VertexBufferPtr   = nullptr;
    IndexBuffer* IndexBufferPtr     = nullptr;
    VertexShader* VertexShaderPtr   = nullptr;
    PixelShader* PixelShaderPtr     = nullptr;
    Material* MatetrialPtr          = nullptr;
    uint32_t entityHandle           = 0xffffffff;
};

struct DrawShadowCommand
{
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
    std::unique_ptr<ConstantBuffer<PerFrameData>> m_perFrameBuffer;       // Slot b0 (VS)
    std::unique_ptr<ConstantBuffer<PerObjectData>> m_perObjectBuffer;     // Slot b1 (VS)
    
    std::unique_ptr<ConstantBuffer<MaterialData>> m_materialBuffer;       // Slot b0 (PS)
    std::unique_ptr<ConstantBuffer<LightingBufferData>> m_lightingBuffer; // Slot b1 (PS)
    std::unique_ptr<ConstantBuffer<PerEntityData>> m_perEntityBuffer;     // Slot b14 (PS)

    std::map<PipelineKey, std::unique_ptr<Pipeline>> m_pipelineCache;
};

} // namespace Core
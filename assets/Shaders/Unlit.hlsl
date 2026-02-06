// Renderer::DrawMesh -> MaterialProps
cbuffer Material : register(b0)
{
    float4 u_ambient;
    float4 u_diffuse;
    float4 u_specular;
    float u_shininess;
    float3 _pad;
};

// Renderer::SubmitLighting
struct LightData
{
    float3 Position;
    float  Range;
    
    float3 Direction;
    float  Intensity;
    
    float3 Color;
    uint  Type; // 0 = Directional, 1 = Point, 2 = Spot
};
cbuffer LightingBuffer : register(b1)
{
    LightData u_lights[16];
    float3 u_cameraPos;
    uint  u_lightCount;
};

struct PixelShaderInput {
    float4 clipPosition: SV_Position;
    float3 worldPosition: POSITION;
    float3 normal: NORMAL;
    float2 texCoord: TEXCOORD;
};

struct PixelShaderOutput {
    float4 color: SV_Target;
};

PixelShaderOutput main(PixelShaderInput input) {
    PixelShaderOutput output;

    output.color = float4(1.0f, 1.0f, 1.0f, 1.0f);
    return output;
}
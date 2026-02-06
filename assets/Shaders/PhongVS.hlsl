// Renderer::SubmitFrameData
cbuffer PerFrame : register(b0)
{
    matrix u_view;
    matrix u_projection;
};

// Renderer::DrawMesh
cbuffer PerObject : register(b1)
{
    matrix u_world;
    matrix u_worldNormal;
};

struct VertexShaderInput {
    float3 position: POSITION;
    float3 normal: NORMAL;
    float2 texCoord: TEXCOORD;
};

struct VertexShaderOutput {
    float4 clipPosition: SV_Position;
    float3 worldPosition: POSITION;
    float3 normal: NORMAL;
    float2 texCoord: TEXCOORD;
};

VertexShaderOutput main(VertexShaderInput input) {
    VertexShaderOutput output;

    float4 clipPos = float4(input.position, 1.0f);

    clipPos = mul(clipPos, u_world);
    output.worldPosition = clipPos.xyz;
    output.normal = normalize(mul(input.normal, (float3x3)u_worldNormal));

    clipPos = mul(clipPos, u_view);
    clipPos = mul(clipPos, u_projection);

    output.clipPosition = clipPos;
    output.texCoord = input.texCoord;
    
    return output;
}
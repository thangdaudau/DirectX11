struct PixelShaderInput {
    float4 clipPosition: SV_Position;
    float3 worldPosition: POSITION;
    float3 normal: NORMAL;
    float2 texCoord: TEXCOORD;
};

struct PixelShaderOutput {
    float4 color: SV_Target0;
};

PixelShaderOutput main(PixelShaderInput input) {
    PixelShaderOutput output;

    output.color = float4(1.0f, 1.0f, 1.0f, 1.0f);
    return output;
}
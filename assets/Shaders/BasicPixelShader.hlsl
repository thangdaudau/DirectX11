struct PixelShaderInput {
    float4 position: SV_Position;
    float4 color: COLOR;
};

struct PixelShaderOutput {
    float4 color: SV_Target;
};

PixelShaderOutput main(PixelShaderInput input) {
    PixelShaderOutput output;
    output.color = input.color;
    return output;
}
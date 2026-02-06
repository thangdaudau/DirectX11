cbuffer PerFrame : register(b0)
{
    matrix View;       // Camera
    matrix Projection; // Thấu kính
};

// cbuffer PerObject : register(b1)
// {
//     matrix World;
// };

struct VertexShaderInput {
    float3 position: POSITION;
    float4 color: COLOR;
};

struct VertexShaderOutput {
    float4 position: SV_Position;
    float4 color: COLOR;
};

VertexShaderOutput main(VertexShaderInput input) {
    VertexShaderOutput output;
    float4 pos = float4(input.position, 1.0f);

    // Thứ tự nhân cực quan trọng:
    // Đỉnh -> World -> View -> Projection
    // pos = mul(pos, World);
    pos = mul(pos, View);
    pos = mul(pos, Projection);

    output.position = pos;
    output.color = input.color;
    return output;
}
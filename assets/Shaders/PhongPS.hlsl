// Renderer::DrawMesh -> MaterialData
cbuffer Material : register(b0)
{
    float4 u_ambient;
    float4 u_diffuse;
    float4 u_specular;
    float u_shininess;
    float3 _padMaterial;
};

// Renderer::SubmitLighting
struct LightData
{
    float3 Position;
    float  Range;
    
    float3 Direction;
    float  Intensity;
    
    float3 Color;
    uint   Type; // 0 = Directional, 1 = Point, 2 = Spot

    float CutOff;
    float OuterCutOff;
    float2 _padLight;

    uint  _IsDefaultAttenuation;
    float Constant;
    float Linear;
    float Quadratic;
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

    float3 N = input.normal; // Đã normalize bên Vertex Shader
    float3 V = normalize(u_cameraPos - input.worldPosition);
    float ambientStrength = 0.1f;
    float specularStrength = 0.5f;
    
    float3 outColor = u_ambient.rgb * ambientStrength;
    for (int i = 0; i < u_lightCount; i++)
    {
        LightData L = u_lights[i];
        float3 LDir;
        float attenuation = 1.0f;

        if (L.Type == 0) // Directional Light
        {
            LDir = -L.Direction;
        }
        else // Point Light / Spot Light
        {
            float3 diff = L.Position - input.worldPosition;
            float dist = length(diff);
            LDir = normalize(diff);

            if (dist > L.Range) continue;
            attenuation = 1.0f / (L.Constant + dist * L.Linear + dist * dist * L.Quadratic);
        }

        float NdotL = max(dot(N, LDir), 0.0f);
        float3 diffuse = u_diffuse.rgb * L.Color * NdotL;
        float3 specular = {0.0f, 0.0f, 0.0f};
        if (NdotL > 0.0f)
        {
            float3 H = normalize(LDir + V);
            float NdotH = max(dot(N, H), 0.0f);
            float specularFactor = pow(NdotH, u_shininess);
            specular = u_specular.rgb * L.Color * specularFactor * specularStrength;
        }
        float spotItensity = 1.0f;
        if (L.Type == 2)
        {
            float theta = max(dot(L.Direction, -LDir), 0.0f);
            spotItensity = saturate((theta - L.OuterCutOff) / (L.CutOff - L.OuterCutOff));
        }

        outColor += (diffuse + specular) * L.Intensity * spotItensity * attenuation;
    }

    output.color = float4(outColor, 1.0f);
    return output;
}
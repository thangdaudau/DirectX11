#pragma once

namespace Core
{
//

#define MAX_LIGHTS 16 // Đủ dùng cho Forward Rendering cơ bản

enum class LightType
{
    Directional,
    Point,
    Spot
};

struct LightData
{
    DirectX::XMFLOAT3 Position  = { 0, 0, 0 };
    float Range                 = 50.0f;                            // Point Light Range (Dùng cho attenuation)
    
    DirectX::XMFLOAT3 Direction = { 0, -1, 0 };                     // Directional Light Dir / Spot Dir
    float Intensity             = 1.0f;
    
    DirectX::XMFLOAT3 Color     = { 1.0f, 0.9f, 0.84f };
    LightType Type              = LightType::Directional;                                // 0: Directional, 1: Point, 2: Spot

    float CutOff                = 0.91f;                            // 25 degrees
    float OuterCutOff           = 0.82f;                            // 31 degrees
    float _padLight[2];

    uint32_t IsDefaultAttenuation = 1;
    float Constant              = 1.0f;
    float Linear                = 0.0f;
    float Quadratic             = 0.0f;
};

struct LightingBufferData // PixelShader slot 1
{
    LightData Lights[MAX_LIGHTS];        // Array light
    DirectX::XMFLOAT3 CameraPos;     // Cần để tính Specular (View Direction)
    uint32_t LightCount;             // Số lượng đèn thực tế đang dùng
};


struct AttenuationPreset
{
    float MaxRange;
    float Constant;
    float Linear;
    float Quadratic;
};
static constexpr AttenuationPreset g_DefaultAttenuationLookup[12] = {
    {7,     1.0f,   0.7f,     1.8f},
    {13,    1.0f,   0.35f,    0.44f},
    {20,    1.0f,   0.22f,    0.20f},
    {32,    1.0f,   0.14f,    0.07f},
    {50,    1.0f,   0.09f,    0.032f},
    {65,    1.0f,   0.07f,    0.017f},
    {100,   1.0f,   0.045f,   0.0075f},
    {160,   1.0f,   0.027f,   0.0028f},
    {200,   1.0f,   0.022f,   0.0019f},
    {325,   1.0f,   0.014f,   0.0007f},
    {600,   1.0f,   0.007f,   0.0002f},
    {3250,  1.0f,   0.0014f,  0.000007f}
};
inline void ApplyDefaultAttenuation(LightData& light)
{
    float range = light.Range;

    for (const auto& preset : g_DefaultAttenuationLookup)
    {
        if (range <= preset.MaxRange)
        {
            light.Constant  = preset.Constant;
            light.Linear    = preset.Linear;
            light.Quadratic = preset.Quadratic;
            return;
        }
    }
}
} // namespace Core

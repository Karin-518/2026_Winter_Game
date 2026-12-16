#ifndef LIGHTING_HLSLI
#define LIGHTING_HLSLI

static const float HALF_LAMBERT_SCALE = 0.5f;

// 光の色を計算
float3 CalcLightColor(float3 normal)
{
    // 法線
    float3 unitNormal = normalize(normal);

    // 光が来る向き
    float3 toLightDir = normalize(-g_common.light[0].direction);
    
    // 内積の結果
    float lightDot = dot(unitNormal, toLightDir) * HALF_LAMBERT_SCALE + HALF_LAMBERT_SCALE;
    
    lightDot *= lightDot;
    
    // 明るさ
    float lambert = saturate(lightDot);
    
    // ライトで照らされた部分の色
    float3 lightColor = g_common.light[0].diffuse * lambert;
    
    // 環境光
    float3 ambientColor = g_common.material.ambientEmissive.rgb + g_common.light[0].ambient.rgb;
    
    // そのピクセルに届く光の合計
    float3 totalLight = lightColor + ambientColor;
    
    return totalLight;
}

#endif
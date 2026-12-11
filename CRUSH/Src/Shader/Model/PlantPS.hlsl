#define PS_INPUT VertexToPixelLit
#include "../Common/VertexToPixelHeader.hlsli"
#include "../Common/Pixel/PixelShader3DHeader.hlsli"

// これより透明なピクセルは描かない
static const float ALPHA_CLIP_THRESHOLD = 0.5f;

PS_OUTPUT main(PS_INPUT input) : SV_TARGET
{
    // テクスチャの色を取る
    float4 textureColor = diffuseMapTexture.Sample(diffuseMapSampler, input.uv);
	
    // 透明な部分を捨てる
    clip(textureColor.a - ALPHA_CLIP_THRESHOLD);
    
    // 法線
    float3 normal = normalize(input.normal);

    // 光が来る向き
    float3 toLightDir = normalize(-g_common.light[0].direction);
    
    // 明るさ
    float lambert = saturate(dot(normal, toLightDir));
    
    // ライトで照らされた部分の色
    float3 lightColor = g_common.light[0].diffuse * lambert;
    
    // 環境光
    float3 ambientColor = g_common.material.ambientEmissive.rgb;
    
    // そのピクセルに届く光の合計
    float3 totalLight = lightColor + ambientColor;
    
    // 物の色
    float3 litColor = textureColor.rgb * input.diffuse.rgb * totalLight;
    
    // 透明度
    float alpha = textureColor.a * input.diffuse.a;
    
    // 最終的な色
    float4 finalColor = float4(litColor, alpha);
    
    return finalColor;
}
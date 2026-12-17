#define PS_INPUT VertexToPixelLit
#include "../Common/VertexToPixelHeader.hlsli"
#include "../Common/Pixel/PixelShader3DHeader.hlsli"
#include "../Common/Pixel/Lighting.hlsli"
#include "../Common/Pixel/Fog.hlsli"

// これより透明なピクセルは描かない
static const float ALPHA_CLIP_THRESHOLD = 0.5f;

PS_OUTPUT main(PS_INPUT input) : SV_TARGET
{
    // テクスチャの色を取る
    float4 textureColor = diffuseMapTexture.Sample(diffuseMapSampler, input.uv);
	
    // 透明な部分を捨てる
    clip(textureColor.a - ALPHA_CLIP_THRESHOLD);
    
    // ピクセルに届く光の合計
    float3 totalLight = CalcLightColor(input.normal);
    
    // 物の色
    float3 litColor = textureColor.rgb * input.diffuse.rgb * totalLight;
    
    // 遠いほど霞ませる
    float3 foggedColor = ApplyFog(litColor, input.vwPos);
    
    // 透明度
    float alpha = textureColor.a * input.diffuse.a;
    
    // 最終的な色
    float4 finalColor = float4(foggedColor, alpha);
    
    return finalColor;
}
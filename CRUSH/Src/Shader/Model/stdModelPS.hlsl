// VS/PS共通
#include "../Common/VertexToPixelHeader.hlsli"

// IN
#define PS_INPUT VertexToPixelLitFog

// PS
#include "../Common/Pixel/PixelShader3DHeader.hlsli"

// 定数バッファ
cbuffer cbParam : register(b4)
{
    float4 g_light_dir;
}


float4 main(PS_INPUT PSInput) : SV_TARGET0
{
    //return float4(
    //    PSInput.normal.x, PSInput.normal.x, PSInput.normal.x, 1.0f);
    
    float4 color;

	// テクスチャーの色を取得
    color = diffuseMapTexture.Sample(diffuseMapSampler, PSInput.uv);
    if (color.a < 0.01f)
    {
        discard;
    }
    
    float3 light = normalize(g_light_dir.rgb);
    float diff = saturate(dot(-light, PSInput.normal));
    float3 ambient = float3(1.0f, 1.0f, 1.0f);
     
    color.rgb *= diff + ambient;
    
    float3 fogColor = float3(0.1f, 0.1f, 0.1f);
    color.rgb = lerp(fogColor, color.rgb, PSInput.fogFactor);

    float3 plColor = float3(1.0f, 1.0f, 0.5f);
    color.rgb += diff * (plColor * PSInput.lightPower);
    
    
	// 関数の戻り値がラスタライザに渡される
    return color;

}
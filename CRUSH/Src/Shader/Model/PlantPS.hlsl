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
    
    // 最終的な色
    float4 finalColor = textureColor * input.diffuse;
    
    return finalColor;
}
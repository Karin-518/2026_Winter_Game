#define PS_INPUT VertexToPixelLit
#include "../Common/VertexToPixelHeader.hlsli"
#include "../Common/Pixel/PixelShader3DHeader.hlsli"
#include "../Common/Pixel/Lighting.hlsli"
#include "../Common/Pixel/Fog.hlsli"

// これより透明なピクセルは描かない
static const float ALPHA_CLIP_THRESHOLD = 0.5f;

// カメラからこの距離より近いと、全部透かす
static const float DITHER_START_DISTANCE = 150.0f;

// カメラからこの距離より遠いと、透かさない
static const float DITHER_END_DISTANCE = 500.0f;

// 網目の模様の大きさ(4x4ピクセルでくり返す)
static const uint DITHER_SIZE = 4;

// 網目の模様
static const float DITHER_PATTERN[16] =
{
    0.0f, 8.0f, 2.0f, 10.0f,
    12.0f, 4.0f, 14.0f, 6.0f,
     3.0f, 11.0f, 1.0f, 9.0f,
    15.0f, 7.0f, 13.0f, 5.0f
};

// 画面のピクセルの位置から、網目のしきい値(0?1)を取り出す
float GetDitherThreshold(float2 pixelPosition)
{
    // 4x4の中での位置
    uint patternX = (uint) pixelPosition.x % DITHER_SIZE;
    uint patternY = (uint) pixelPosition.y % DITHER_SIZE;

    // 配列の番号
    uint patternIndex = patternY * DITHER_SIZE + patternX;

    // 0?15 を 0?1 にする
    float threshold = (DITHER_PATTERN[patternIndex] + 0.5f) / 16.0f;

    return threshold;
}

PS_OUTPUT main(PS_INPUT input) : SV_TARGET
{
    // ---- カメラに近い葉を網目状に透かす ----

    // カメラからの距離
    float distanceFromCamera = length(input.vwPos);

    // 残す割合(0:全部透かす ? 1:全部残す)
    float visibleRate = (distanceFromCamera - DITHER_START_DISTANCE) / (DITHER_END_DISTANCE - DITHER_START_DISTANCE);
    visibleRate = saturate(visibleRate);

    // 残す割合が網目のしきい値より小さいピクセルを捨てる
    clip(visibleRate - GetDitherThreshold(input.svPos.xy));

    // ---- ここから下は ModelPS と同じ ----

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
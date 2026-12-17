#ifndef FOG_HLSLI
#define FOG_HLSLI

// フォグがかかり始める距離
static const float FOG_START_DISTANCE = 3500.0f;

// フォグが一番濃くなる距離
static const float FOG_END_DISTANCE = 6000.0f;

// フォグの一番濃い時の強さ
static const float FOG_MAX_STRENGTH = 0.85f;

// フォグの色
static const float3 FOG_COLOR = float3(150.0f / 255.0f, 160.0f / 255.0f, 170.0f / 255.0f);

float3 ApplyFog(float3 objectColor, float3 viewPosition)
{
    // カメラからの距離
    float distanceFromCamera = length(viewPosition);

    // フォグのかかり具合
    float fogRate = (distanceFromCamera - FOG_START_DISTANCE) / (FOG_END_DISTANCE - FOG_START_DISTANCE);
    fogRate = saturate(fogRate);

    // 一番濃いときでも少しだけ物の色を残す
    fogRate *= FOG_MAX_STRENGTH;

    // 物の色をフォグの色に近づける
    float3 foggedColor = lerp(objectColor, FOG_COLOR, fogRate);

    return foggedColor;
}

#endif
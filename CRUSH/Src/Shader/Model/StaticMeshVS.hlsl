#define VERTEX_INPUT DX_MV1_VERTEX_TYPE_1FRAME
#define VS_OUTPUT VertexToPixelLit
#include "../Common/VertexToPixelHeader.hlsli"
#include "../Common/Vertex/VertexShader3DHeader.hlsli"

VS_OUTPUT main(VS_INPUT input)
{
    VS_OUTPUT output;
    
    // ローカル座標
    float4 localPos = float4(input.pos, 1.0f);
    
    // ローカル　→　ワールド
    float3 worldPos = mul(localPos, g_base.localWorldMatrix);
    output.worldPos = worldPos;
    
    // ワールド　→　ビュー
    float3 viewPos = mul(float4(worldPos, 1.0f), g_base.viewMatrix);
    output.vwPos = viewPos;
    
    // ビュー　→　プロジェクション
    output.svPos = mul(float4(viewPos, 1.0f), g_base.projectionMatrix);
       
    // テクスチャ座標
    output.uv = input.uv0.xy;
    
    //　法線
    // ローカル　→　ワールド
    float3 worldNormal = mul(float4(input.norm, 0.0f), g_base.localWorldMatrix);
    
    // ワールド　→　ビュー
    output.normal = normalize(mul(float4(worldNormal, 0.0f), g_base.viewMatrix));
    
    // ライトの向き
    output.lightDir = float3(0.0f, 0.0f, 0.0f);
    
    // ライトから見た座標
    output.lightAtPos = float3(0.0f, 0.0f, 0.0f);
    
    // マテリアルの色
    output.diffuse = g_common.material.diffuse;
    
    return output;
}
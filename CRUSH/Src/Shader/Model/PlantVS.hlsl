#define VERTEX_INPUT DX_MV1_VERTEX_TYPE_1FRAME
#include "../Common/VertexToPixelHeader.hlsli"
#include "../Common/Vertex/VertexShader3DHeader.hlsli"

VS_OUTPUT main(VS_INPUT input)
{
    VS_OUTPUT output;
    
    // ローカル座標
    float4 localPos = float4(input.pos, 1.0f);
    
    // ローカル　→　ワールド
    float3 worldPos = mul(localPos, g_base.localWorldMatrix);
    
    // ワールド　→　ビュー
    float3 viewPos = mul(float4(worldPos, 1.0f), g_base.viewMatrix);
    
    // ビュー　→　プロジェクション
    output.svPos = mul(float4(viewPos, 1.0f), g_base.projectionMatrix);
        
    // テクスチャ座標
    output.uv = input.uv0.xy;
    
    // マテリアルの色
    output.diffuse = g_common.material.diffuse;
    
    // スペキュラ
    output.specular = float4(0.0f, 0.0f, 0.0f, 0.0f);
    
    return output;
}
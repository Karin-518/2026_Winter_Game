// スキンメッシュ(ボーンで動くモデル)用の頂点シェーダーの共通部分
//
// このファイルは直接コンパイルしない。
// 型ごとの .hlsl で VERTEX_INPUT を決めてから、このファイルをインクルードする。
//   SkinMesh4FrameVS.hlsl     … 4FRAME
//   SkinMesh8FrameVS.hlsl     … 8FRAME
//   SkinMeshNmap4FrameVS.hlsl … NMAP_4FRAME
//   SkinMeshNmap8FrameVS.hlsl … NMAP_8FRAME

// 出力は植物と同じ、法線付きの構造体
#define VS_OUTPUT VertexToPixelLit

#include "../Common/VertexToPixelHeader.hlsli"
#include "../Common/Vertex/VertexShader3DHeader.hlsli"

// ボーン8本までの型かどうか(8本なら、2組目のインデックスとウエイトも使う)
#if (VERTEX_INPUT == DX_MV1_VERTEX_TYPE_8FRAME) || (VERTEX_INPUT == DX_MV1_VERTEX_TYPE_NMAP_8FRAME)
#define USE_BONE_8 1
#else
#define USE_BONE_8 0
#endif

// 1本のボーンの行列に、ウエイトを掛けて足し込む
//   boneIndex   ：ボーンの行列の場所(DxLibが3行分ずつの番号で入れてくれている)
//   boneWeight  ：そのボーンの影響の割合(0.0～1.0)
//   blendMatrix ：足し込み先(3行分。1行がfloat4)
void AddBoneMatrix(int boneIndex, float boneWeight, inout float4 blendMatrix[3])
{
    blendMatrix[0] += g_localWorldMatrix.lwMatrix[boneIndex + 0] * boneWeight;
    blendMatrix[1] += g_localWorldMatrix.lwMatrix[boneIndex + 1] * boneWeight;
    blendMatrix[2] += g_localWorldMatrix.lwMatrix[boneIndex + 2] * boneWeight;
}

VS_OUTPUT main(VS_INPUT input)
{
    VS_OUTPUT output;

    // ---- ボーンの行列を混ぜる(スキニング) ----

    // 影響するボーンの行列を、ウエイトの割合で足し合わせた行列(ローカル → ワールド)
    float4 blendMatrix[3];
    blendMatrix[0] = float4(0.0f, 0.0f, 0.0f, 0.0f);
    blendMatrix[1] = float4(0.0f, 0.0f, 0.0f, 0.0f);
    blendMatrix[2] = float4(0.0f, 0.0f, 0.0f, 0.0f);

    // 1組目(ボーン1～4本目)
    AddBoneMatrix(input.blendIndices0.x, input.blendWeight0.x, blendMatrix);
    AddBoneMatrix(input.blendIndices0.y, input.blendWeight0.y, blendMatrix);
    AddBoneMatrix(input.blendIndices0.z, input.blendWeight0.z, blendMatrix);
    AddBoneMatrix(input.blendIndices0.w, input.blendWeight0.w, blendMatrix);

#if USE_BONE_8
    // 2組目(ボーン5～8本目)
    AddBoneMatrix(input.blendIndices1.x, input.blendWeight1.x, blendMatrix);
    AddBoneMatrix(input.blendIndices1.y, input.blendWeight1.y, blendMatrix);
    AddBoneMatrix(input.blendIndices1.z, input.blendWeight1.z, blendMatrix);
    AddBoneMatrix(input.blendIndices1.w, input.blendWeight1.w, blendMatrix);
#endif

    // ---- 座標の変換 ----

    // ローカル座標(位置なので w=1)
    float4 localPos = float4(input.pos, 1.0f);

    // ローカル → ワールド(混ぜた行列の各行と内積を取る)
    float3 worldPos;
    worldPos.x = dot(localPos, blendMatrix[0]);
    worldPos.y = dot(localPos, blendMatrix[1]);
    worldPos.z = dot(localPos, blendMatrix[2]);
    output.worldPos = worldPos;

    // ワールド → ビュー
    float3 viewPos = mul(float4(worldPos, 1.0f), g_base.viewMatrix);
    output.vwPos = viewPos;

    // ビュー → プロジェクション
    output.svPos = mul(float4(viewPos, 1.0f), g_base.projectionMatrix);

    // テクスチャ座標
    output.uv = input.uv0.xy;

    // ---- 法線の変換 ----

    // ローカルの法線(向きなので w=0：移動の影響を受けない)
    float4 localNormal = float4(input.norm, 0.0f);

    // ローカル → ワールド(位置と同じ、混ぜた行列を使う)
    float3 worldNormal;
    worldNormal.x = dot(localNormal, blendMatrix[0]);
    worldNormal.y = dot(localNormal, blendMatrix[1]);
    worldNormal.z = dot(localNormal, blendMatrix[2]);

    // ワールド → ビュー(DxLibのライトの向きがビュー空間なので合わせる)
    output.normal = normalize(mul(float4(worldNormal, 0.0f), g_base.viewMatrix));

    // ライトの向き(ローカル空間)。法線マップを使わないので0
    output.lightDir = float3(0.0f, 0.0f, 0.0f);

    // ライトから見た座標。リアルタイム影を作るまでは0
    output.lightAtPos = float3(0.0f, 0.0f, 0.0f);

    // マテリアルの色
    output.diffuse = g_common.material.diffuse;

    return output;
}

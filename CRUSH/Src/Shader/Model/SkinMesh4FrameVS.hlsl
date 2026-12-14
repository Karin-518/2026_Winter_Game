// スキンメッシュ用の頂点シェーダー(4FRAME：ボーン4本まで)
// 中身は SkinMeshVS.hlsli にある。ここでは頂点の型を決めるだけ

#define VERTEX_INPUT DX_MV1_VERTEX_TYPE_4FRAME
#include "SkinMeshVS.hlsli"

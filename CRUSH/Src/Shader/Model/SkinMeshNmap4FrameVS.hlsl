// スキンメッシュ用の頂点シェーダー(NMAP_4FRAME：法線マップ付き・ボーン4本まで)
// 中身は SkinMeshVS.hlsli にある。ここでは頂点の型を決めるだけ

#define VERTEX_INPUT DX_MV1_VERTEX_TYPE_NMAP_4FRAME
#include "SkinMeshVS.hlsli"

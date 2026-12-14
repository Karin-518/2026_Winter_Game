// スキンメッシュ用の頂点シェーダー(NMAP_8FRAME：法線マップ付き・ボーン8本まで)
// 中身は SkinMeshVS.hlsli にある。ここでは頂点の型を決めるだけ

#define VERTEX_INPUT DX_MV1_VERTEX_TYPE_NMAP_8FRAME
#include "SkinMeshVS.hlsli"

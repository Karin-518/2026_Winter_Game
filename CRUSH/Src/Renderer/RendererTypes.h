#pragma once

// 自作の定数バッファをセットするスロット番号
// (0〜3番はDXライブラリが使っているので、4番から使う)
enum class CONST_BUF_SLOT
{
	PS_USER = 4,	// ピクセルシェーダー用(HLSLの register(b4))
	VS_USER = 7,	// 頂点シェーダー用(HLSLの register(b7))
};

// テクスチャアドレスタイプ(UVが0〜1の外に出たときの扱い)
// 値はDXライブラリの DX_TEXADDRESS_〇〇 と同じ並び
enum class TEXADDRESS
{
	NONE = 0,
	WRAP,		// 繰り返す
	MIRROR,		// 反転しながら繰り返す
	CLAMP,		// 端の色を伸ばす
	BORDER,		// 黒(枠の色)にする
	MAX
};
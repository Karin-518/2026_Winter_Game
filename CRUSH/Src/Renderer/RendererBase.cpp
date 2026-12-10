#include <DxLib.h>
#include "RendererBase.h"

void RendererBase::Draw(void)
{
	// 準備
	SetUpShader();

	// テクスチャアドレスタイプを変更
	int addressType = static_cast<int>(GetTextureAddress());
	SetTextureAddressModeUV(addressType, addressType);

	// 描画
	DrawMain();

	// テクスチャアドレスタイプを元に戻す
	SetTextureAddressModeUV(DX_TEXADDRESS_CLAMP, DX_TEXADDRESS_CLAMP);

	// 後始末
	CleanUpShader();
}
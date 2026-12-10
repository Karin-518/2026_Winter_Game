#pragma once
#include "RendererTypes.h"

// Rendererの基底クラス(Template Method)
// 描画の流れ(準備 → 描画 → 後始末)はここで決めて、
// それぞれの中身は派生クラスに書く
class RendererBase
{
public:

	virtual ~RendererBase(void) = default;

	// 描画(派生クラスでは変えない)
	void Draw(void);

protected:

	// シェーダー・定数バッファ・テクスチャを設定する
	virtual void SetUpShader(void) = 0;

	// 実際に描画する
	virtual void DrawMain(void) = 0;

	// シェーダー・テクスチャの設定を解除する
	virtual void CleanUpShader(void) = 0;

	// 使うテクスチャアドレスタイプ
	virtual TEXADDRESS GetTextureAddress(void) const = 0;
};

#include "PixelRenderer.h"

PixelRenderer::PixelRenderer(PixelMaterial& pixelMaterial)
	:
	pos_(),
	size_(),
	vertexs_(),
	indexes_(),
	pixelMaterial_(pixelMaterial)
{
}

PixelRenderer::~PixelRenderer(void)
{
}

void PixelRenderer::MakeSquereVertex(Vector2 pos, Vector2 size)
{
	pos_ = pos;
	size_ = size;

	// 四角形の左上と右下
	float left = pos.x;
	float top = pos.y;
	float right = pos.x + size.x;
	float bottom = pos.y + size.y;

	// ４頂点の初期化
	for (int i = 0; i < NUM_VERTEX; i++)
	{
		vertexs_[i].rhw = 1.0f;
		vertexs_[i].dif = GetColorU8(255, 255, 255, 255);
		vertexs_[i].spc = GetColorU8(255, 255, 255, 255);
		vertexs_[i].su = 0.0f;
		vertexs_[i].sv = 0.0f;
	}

	// 左上
	vertexs_[0].pos = VGet(left, top, 0.0f);
	vertexs_[0].u = 0.0f;
	vertexs_[0].v = 0.0f;

	// 右上
	vertexs_[1].pos = VGet(right, top, 0.0f);
	vertexs_[1].u = 1.0f;
	vertexs_[1].v = 0.0f;

	// 右下
	vertexs_[2].pos = VGet(right, bottom, 0.0f);
	vertexs_[2].u = 1.0f;
	vertexs_[2].v = 1.0f;

	// 左下
	vertexs_[3].pos = VGet(left, bottom, 0.0f);
	vertexs_[3].u = 0.0f;
	vertexs_[3].v = 1.0f;

	/*
		0-----1
		|  ／ |
		|／   |
		3-----2
	*/

	// 頂点インデックス(0-1-3 と 1-2-3 の三角形2枚)
	indexes_[0] = 0;
	indexes_[1] = 1;
	indexes_[2] = 3;

	indexes_[3] = 1;
	indexes_[4] = 2;
	indexes_[5] = 3;
}

void PixelRenderer::MakeSquereVertex(void)
{
	MakeSquereVertex(pos_, size_);
}

void PixelRenderer::SetPos(Vector2 pos)
{
	pos_ = pos;
}

void PixelRenderer::SetSize(Vector2 size)
{
	size_ = size;
}

void PixelRenderer::Draw(int x, int y)
{
	pos_.x = static_cast<float>(x);
	pos_.y = static_cast<float>(y);
	MakeSquereVertex();
	Draw();
}

void PixelRenderer::SetUpShader(void)
{
	// ピクセルシェーダー設定
	SetUsePixelShader(pixelMaterial_.GetShader());

	// テクスチャをスロット0番から順にセット
	const auto& textures = pixelMaterial_.GetTextures();
	int textureCount = static_cast<int>(textures.size());
	for (int slot = 0; slot < textureCount; slot++)
	{
		SetUseTextureToShader(slot, textures[slot]);
	}

	// 定数バッファ
	pixelMaterial_.GetConstantBuffer().Apply(DX_SHADERTYPE_PIXEL, CONST_BUF_SLOT::PS_USER);
}

void PixelRenderer::DrawMain(void)
{
	DrawPolygonIndexed2DToShader(vertexs_, NUM_VERTEX, indexes_, NUM_POLYGON);
}

void PixelRenderer::CleanUpShader(void)
{
	// テクスチャ解除
	int textureCount = static_cast<int>(pixelMaterial_.GetTextures().size());
	for (int slot = 0; slot < textureCount; slot++)
	{
		SetUseTextureToShader(slot, -1);
	}

	// ピクセルシェーダー解除
	SetUsePixelShader(-1);
}

TEXADDRESS PixelRenderer::GetTextureAddress(void) const
{
	return pixelMaterial_.GetTextureAddress();
}

#pragma once
#include <vector>
#include <DxLib.h>
#include "DamageNumber.h"

// ボスのダメージの数字をまとめて管理する
class DamageNumberManager
{
public:

	DamageNumberManager(void);
	~DamageNumberManager(void);

	void Init(void);
	void Update(void);
	void Draw(void) const;
	void Release(void);

	// ダメージの数字を出す
	void Spawn(const VECTOR& worldPos, int damage, bool isWoundHit);

private:

	// 表示中の数字
	std::vector<DamageNumber> numbers_;

	// 数字のフォント(全部の数字で使い回す)
	int fontHandle_;
};
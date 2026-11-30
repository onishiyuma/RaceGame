#pragma once
namespace
{
	float Clamp(float value, float minValue, float maxValue)
	{
		if (value < minValue) return minValue;
		if (value > maxValue) return maxValue;
		return value;
	}
}

/// <summary>
/// 車の入力
/// </summary>
struct CarInput
{
	float accelerator = 0.0f; // アクセル量（0.0～1.0）
	float brake = 0.0f;       // ブレーキ量（0.0～1.0）
	float steering = 0.0f;    // ハンドル操作量（-1.0～1.0）
	float vertical = 0.0f;    // スティックの上下入力（-1.0～1.0）
	bool hopDrift = false;    // ミニジャンプ・ドリフト操作
	bool useItem = false;     // アイテム操作

	/// <summary>
	/// 各入力値を有効範囲に制限したCarInputを返す。
	/// </summary>
	CarInput Clamped() const
	{
		CarInput result = *this;

		result.accelerator = Clamp(accelerator, 0.0f, 1.0f);
		result.brake = Clamp(brake, 0.0f, 1.0f);
		result.steering = Clamp(steering, -1.0f, 1.0f);
		result.vertical = Clamp(vertical, -1.0f, 1.0f);

		return result;
	}
};
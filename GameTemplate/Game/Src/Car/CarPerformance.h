#pragma once

/// <summary>
/// 車の性能
/// </summary>
struct CarPerformance
{
	//TODO:まだ仮
	float maxSpeed = 0.0f;
	float acceleration = 0.0f;
	float handling = 0.0f;
	float weight = 0.0f;
	float driftChargeRate = 0.0f;

	/// <summary>
	/// 各性能値が負にならないように補正したCarPerformanceを返す。
	/// </summary>
	CarPerformance Clamped() const
	{
		CarPerformance result = *this;

		result.maxSpeed = std::max(0.0f, maxSpeed);
		result.acceleration = std::max(0.0f, acceleration);
		result.handling = std::max(0.0f, handling);
		result.weight = std::max(0.0f, weight);
		result.driftChargeRate = std::max(0.0f, driftChargeRate);

		return result;
	}
};
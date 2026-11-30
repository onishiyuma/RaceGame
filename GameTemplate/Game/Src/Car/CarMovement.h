#pragma once
#include "CarInput.h"
#include "CarPerformance.h"
#include "CarPhysicsState.h"

class CarCollisionResult;
struct GroundContact;

/// <summary>
/// 1ステップの運動計算に使用する加速度。
/// </summary>
struct MotionInput
{
	Vector3 linearAcceleration = Vector3::Zero;
	Vector3 angularAcceleration = Vector3::Zero;
};

/// <summary>
///
/// </summary>
struct ObstacleResolveResult
{
	CarPhysicsState state;							//補正後の車の状態
	Vector3 remainingDisplacement = Vector3::Zero;	//残りの移動量
};

class CarMovement
{
public:
	CarMovement() = default;
	~CarMovement() = default;

	/// <summary>
	/// 車の初期位置・回転・性能を設定する。
	/// </summary>
	bool Init(
		const CarPerformance& performance,
		const Vector3& position,
		const Quaternion& rotation
	);



	/// <summary>
	/// 入力から移動予定の位置・回転・速度を計算する。
	/// </summary>
	/// <param name="input"></param>
	/// <param name="deltaTime"></param>
	/// <returns></returns>
	CarPhysicsState PredictMove(
		const CarInput& input,
		float deltaTime
	)const;

	/// <summary>
	/// 障害物との衝突結果に応じて、車の移動予定位置を補正する。
	/// </summary>
	/// <param name="prediction"></param>
	/// <param name=""></param>
	/// <param name="collision"></param>
	/// <returns></returns>
	ObstacleResolveResult ResolveObstacleCollision(
		const CarPhysicsState& start,
		const CarPhysicsState& prediction,
		const CarCollisionResult& collision
	) const;

	/// <summary>
	/// 地面判定結果をもとに、移動予定状態の高さと接地状態を補正する。
	/// </summary>
	/// <param name="state">障害物との衝突を反映した移動予定状態。</param>
	/// <param name="ground">車体の下にある地面の判定結果。</param>
	void ResolveGroundContact(
		CarPhysicsState& state,
		const GroundContact& ground
	) const;

	/// <summary>
	/// 補正後の移動状態を、車の現在の状態として確定する。
	/// </summary>
	/// <param name="state">障害物との衝突と接地を反映した移動状態。</param>
	void CommitMove(const CarPhysicsState& state)
	{
		m_state = state;
	}

	/// <summary>
	/// 車の現在の状態を取得する。
	/// </summary>
	const CarPhysicsState& GetState() const { return m_state; }

	/// <summary>
	/// 現在の前進速度を取得する。
	/// </summary>
	float GetSpeed() const {
		Vector3 velocity = m_state.velocity;
		return velocity.Length();
	}

	Vector3 GetForwardDirection() const
	{
		Vector3 forward = Vector3::Front;
		m_state.rotation.Apply(forward);
		return forward;
	}

	/// <summary>
	/// 積分後の水平速度が最高速度を超えないように
	/// 水平方向の加速度を補正する。
	/// </summary>
	void LimitHorizontalAcceleration(
		const CarPhysicsState& state,
		MotionInput& motionInput,
		float deltaTime
	) const;

private:

	// 走行機能

	/// <summary>
	/// アクセル入力と走行状態に応じて駆動加速度を加える。
	/// </summary>
	void ApplyDrive(
		const CarPhysicsState& state,
		const CarInput& input,
		MotionInput& motionInput
	) const;

	/// <summary>
	/// ブレーキ入力と走行状態に応じて減速を適用する。
	/// </summary>
	void ApplyBrake(
		const CarPhysicsState& state,
		const CarInput& input,
		MotionInput& motionInput,
		float deltaTime
	) const;

	/// <summary>
	/// 駆動・ブレーキ操作がない場合の自然減速を適用する。
	/// </summary>
	void ApplyCoasting(
		const CarPhysicsState& state,
		const CarInput& input,
		MotionInput& motionInput,
		float deltaTime
	) const;

	/// <summary>
	/// 重力による加速度を運動計算への入力に加える。
	/// </summary>
	void ApplyGravity(
		MotionInput& motionInput
	) const;

	void UpdateSteering(
		CarPhysicsState& state,
		const CarInput& input,
		float deltaTime
	) const;

	void UpdateDrift(
		CarPhysicsState& state,
		const CarInput& input,
		float deltaTime
	) const;

	/// <summary>
	/// 水平速度を減少させる加速度を計算する。
	/// 減速によって速度が反転しないように制限する。
	/// </summary>
	Vector3 CalculateDeceleration(
		const CarPhysicsState& state,
		float deceleration,
		float deltaTime
	) const;

	/// <summary>
	/// 運動計算への入力をもとに運動状態を時間積分する。
	/// </summary>
	void IntegrateMotion(
		CarPhysicsState& state,
		const MotionInput& motionInput,
		float deltaTime
	) const;

private:
	CarPhysicsState m_state;
	CarPerformance m_performance;
};
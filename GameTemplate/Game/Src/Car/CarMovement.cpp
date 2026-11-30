#include "stdafx.h"
#include <algorithm>
#include "CarMovement.h"
#include "CarCollider.h"

namespace
{
	// 車種に依存しない共通の減速パラメータ。
	constexpr float BRAKE_DECELERATION = 900.0f;
	constexpr float COAST_DECELERATION = 150.0f;
	// 車体の底面を地面まで下げて接地させる最大距離。
	constexpr float GROUND_SNAP_DISTANCE = 2.0f;

	const Vector3 GRAVITY_ACCELERATION{
	0.0f, -980.0f, 0.0f
	};

	Vector3 RemoveInwardComponent(
		const Vector3& vector,
		const Vector3& normal)
	{
		const float dot =
			vector.x * normal.x +
			vector.y * normal.y +
			vector.z * normal.z;

		// 障害物から離れる方向の成分は取り除かない。
		if (dot >= 0.0f)
		{
			return vector;
		}

		return vector - normal * dot;
	}
}

bool CarMovement::Init(
	const CarPerformance& performance,
	const Vector3& position,
	const Quaternion& rotation)
{
	// 性能値を有効範囲に補正して保持する
	m_performance = performance.Clamped();

	m_state = CarPhysicsState{};
	m_state.position = position;
	m_state.rotation = rotation;

	return true;
}

CarPhysicsState CarMovement::PredictMove(
	const CarInput& input,
	float deltaTime
)const
{
	//移動予測用のCarPhysicsStateを作る。
	CarPhysicsState prediction = m_state;

	if (deltaTime <= 0.0f) return prediction;

	// 入力値を有効範囲に制限する。
	const CarInput clampedInput = input.Clamped();

	// 移動計算に使用する加速度を格納する構造体。
	MotionInput motionInput{};

	UpdateSteering(prediction, clampedInput, deltaTime);
	UpdateDrift(prediction, clampedInput, deltaTime);

	//車の機能を適用。
	{
		ApplyDrive(prediction, clampedInput, motionInput);
		ApplyBrake(prediction, clampedInput, motionInput, deltaTime);
		ApplyCoasting(prediction, clampedInput, motionInput, deltaTime);
		ApplyGravity(motionInput);
	}

	LimitHorizontalAcceleration(prediction, motionInput, deltaTime);

	//移動状態を積分して、移動予定位置・速度を計算する。
	IntegrateMotion(prediction, motionInput, deltaTime);

	return prediction;
}

ObstacleResolveResult CarMovement::ResolveObstacleCollision(
	const CarPhysicsState& start,
	const CarPhysicsState& prediction,
	const CarCollisionResult& collision
) const
{
	ObstacleResolveResult result{};
	result.state = prediction;

	// 衝突がなければ予定位置まで移動できる。
	if (!collision.isHit)
	{
		return result;
	}

	const Vector3 displacement =
		prediction.position - start.position;

	const float distance = displacement.Length();

	const float hitFraction = std::max(
		0.0f,
		std::min(1.0f, collision.hitFraction)
	);

	// 誤差による障害物へのめり込みを防ぐ。
	constexpr float COLLISION_MARGIN = 0.1f;

	float safeFraction = hitFraction;

	if (distance > 0.0f)
	{
		safeFraction = std::max(
			0.0f,
			hitFraction - COLLISION_MARGIN / distance
		);
	}

	// 衝突直前まで移動する。
	result.state.position =
		start.position + displacement * safeFraction;

	Vector3 normal = collision.hitNormal;

	if (normal.Length() <= 0.0001f)
	{
		return result;
	}

	normal.Normalize();

	// 障害物に向かう速度成分を取り除く。
	result.state.velocity =
		RemoveInwardComponent(
			result.state.velocity,
			normal
		);

	// 衝突によって消化できなかった移動量を計算する。
	const Vector3 remainingDisplacement =
		displacement * (1.0f - safeFraction);

	// 残りの移動量を障害物に沿う方向に補正する。
	result.remainingDisplacement =
		RemoveInwardComponent(
			remainingDisplacement,
			normal
		);

	return result;
}

void CarMovement::ResolveGroundContact(CarPhysicsState& state, const GroundContact& ground) const
{
	//床が見つかってかつ、
	//床までの距離がGROUND_SNAP_DISTANCE以下でかつ、
	//上に上昇してないなら接地状態にする。
	state.isGrounded =
		ground.isHit &&
		ground.distance <= GROUND_SNAP_DISTANCE &&
		state.velocity.y <= 0.0f;

	// 接地していなければ、床の法線は上向きにする。
	if (!state.isGrounded)
	{
		state.groundNormal = Vector3::Up;
		return;
	}

	// 床が底面より下なら車を下げ、めり込んでいれば持ち上げる。
	state.position.y -= ground.distance;
	state.velocity.y = 0.0f;
	state.groundNormal = ground.hitNormal;
}

void CarMovement::LimitHorizontalAcceleration(const CarPhysicsState& state, MotionInput& motionInput, float deltaTime) const
{
	if (deltaTime <= 0.0f) return;

	Vector3 horizontalVelocity = state.velocity;
	horizontalVelocity.y = 0.0f;

	Vector3 horizontalAcceleration = motionInput.linearAcceleration;
	horizontalAcceleration.y = 0.0f;

	// 加速度を適用した後の水平速度を予測する。
	Vector3 nextVelocity =
		horizontalVelocity + horizontalAcceleration * deltaTime;

	const float nextSpeed = nextVelocity.Length();

	if (nextSpeed <= m_performance.maxSpeed) return;

	// 最高速度を超えないように速度を制限する。
	nextVelocity *= m_performance.maxSpeed / nextSpeed;

	// 制限後の速度になるように加速度を逆算する。
	const Vector3 limitedAcceleration =
		(nextVelocity - horizontalVelocity) * (1.0f / deltaTime);

	motionInput.linearAcceleration.x = limitedAcceleration.x;
	motionInput.linearAcceleration.z = limitedAcceleration.z;
}

void CarMovement::ApplyDrive(
	const CarPhysicsState& state,
	const CarInput& input,
	MotionInput& motionInput
)const
{
	if (!state.isGrounded) return;

	// ブレーキ操作を優先する。
	if (input.brake > 0.0f) return;
	if (input.accelerator <= 0.0f) return;

	Vector3 forward = Vector3::Front;
	state.rotation.Apply(forward);
	forward.y = 0.0f;

	if (forward.Length() <= 0.0f) return;

	forward.Normalize();

	motionInput.linearAcceleration +=
		forward *
		m_performance.acceleration *
		input.accelerator;
}

void CarMovement::ApplyBrake(
	const CarPhysicsState& state,
	const CarInput& input,
	MotionInput& motionInput,
	float deltaTime
)const
{
	if (!state.isGrounded) return;
	if (input.brake <= 0.0f) return;

	motionInput.linearAcceleration +=
		CalculateDeceleration(
			state,
			BRAKE_DECELERATION * input.brake,
			deltaTime
		);
}

void CarMovement::ApplyCoasting(
	const CarPhysicsState& state,
	const CarInput& input,
	MotionInput& motionInput,
	float deltaTime
)const
{
	if (!state.isGrounded) return;

	// 駆動中とブレーキ中は自然減速を適用しない。
	if (input.accelerator > 0.0f) return;
	if (input.brake > 0.0f) return;

	motionInput.linearAcceleration +=
		CalculateDeceleration(
			state,
			COAST_DECELERATION,
			deltaTime
		);
}

void CarMovement::ApplyGravity(
	MotionInput& motionInput
) const
{
	motionInput.linearAcceleration += GRAVITY_ACCELERATION;
}

void CarMovement::UpdateSteering(
	CarPhysicsState& state,
	const CarInput& input,
	float deltaTime) const
{

	if (!state.isGrounded) return;

	const float steering = input.steering;

	// 水平方向の速度を取得する。
	Vector3 horizontalVelocity = state.velocity;
	horizontalVelocity.y = 0.0f;
	const float speed = horizontalVelocity.Length();

	// 停止中は旋回しない。
	if (speed <= 0.0f || steering == 0.0f)return;

	// handlingは1秒あたりの最大旋回角度（度）。
	const float rotationAngle =
		steering * m_performance.handling * deltaTime;

	Quaternion rotation;
	rotation.SetRotationDegY(rotationAngle);

	state.rotation = rotation * state.rotation;

	// 車の向きに合わせて速度の方向も変更する。
	// TODO:今は横滑りしない単純な挙動にする。
	Vector3 forward = Vector3::Front;
	state.rotation.Apply(forward);
	forward.y = 0.0f;

	if (forward.Length() > 0.0f)
	{
		forward.Normalize();

		state.velocity.x = forward.x * speed;
		state.velocity.z = forward.z * speed;
	}
}

void CarMovement::UpdateDrift(
	CarPhysicsState& state,
	const CarInput& input,
	float deltaTime) const
{
	//TODO:ドリフトの仕様が決まったら実装。
}

Vector3 CarMovement::CalculateDeceleration(
	const CarPhysicsState& state,
	float deceleration,
	float deltaTime
) const
{
	Vector3 horizontalVelocity = state.velocity;
	horizontalVelocity.y = 0.0f;

	const float speed = horizontalVelocity.Length();

	if (speed <= 0.0f || deltaTime <= 0.0f)
		return Vector3::Zero;

	horizontalVelocity.Normalize();

	// 減速によって速度が反転することを防ぐ。
	const float actualDeceleration =
		std::min(deceleration, speed / deltaTime);

	return horizontalVelocity * -actualDeceleration;
}

void CarMovement::IntegrateMotion(
	CarPhysicsState& state,
	const MotionInput& motionInput,
	float deltaTime
) const
{
	state.position +=
		state.velocity * deltaTime +
		motionInput.linearAcceleration *
		(0.5f * deltaTime * deltaTime);

	state.velocity +=
		motionInput.linearAcceleration * deltaTime;
}

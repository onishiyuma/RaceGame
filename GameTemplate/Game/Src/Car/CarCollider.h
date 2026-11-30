#pragma once
class CarPhysicsState;

struct CarCollisionResult
{
	bool isHit = false;
	Vector3 hitPosition = Vector3::Zero;
	Vector3 hitNormal = Vector3::Zero;
	float hitFraction = 1.0f;
};

struct GroundContact
{
	bool isHit = false;

	Vector3 hitPosition = Vector3::Zero;
	Vector3 hitNormal = Vector3::Up;

	float distance = 0.0f;
};

class CarCollider
{
public:
	bool Init(const Vector3& size);

#ifdef K2_DEBUG
	// 初期配置で障害物に埋まっている最大深さ。走行可能な床とTriggerは除外する。
	float GetInitialObstaclePenetrationDepth(
		const Vector3& position, const Quaternion& rotation) const;
#endif

	/// <summary>
	/// 車体を開始位置から終了位置まで移動させた際の衝突を判定する。
	/// 接触応答のないTriggerは判定対象から除外する。
	/// </summary>
	/// <param name="startPosition">移動開始位置。</param>
	/// <param name="startRotation">移動開始時の回転。</param>
	/// <param name="endPosition">移動終了予定位置。</param>
	/// <param name="endRotation">移動終了予定時の回転。</param>
	/// <returns>衝突の有無、接触位置、法線、移動経路上の衝突割合。</returns>
	CarCollisionResult CheckObstacleCollision(
		const Vector3& startPosition,
		const Quaternion& startRotation,
		const Vector3& endPosition,
		const Quaternion& endRotation
	) const;

	/// <summary>
	/// 車体の中心から下方向にレイを飛ばし、走行可能な地面を調べる。
	/// </summary>
	/// <param name="position">車体の中心位置。</param>
	/// <param name="probeDistance">車体の底面から下方向に調べる追加距離。</param>
	/// <returns>地面の検出結果。</returns>
	GroundContact CheckGround(
		const Vector3& position,
		float probeDistance
	) const;


private:
	BoxCollider m_collider;
	bool m_isInitialized = false;
	float m_halfHeight = 0.0f;
};

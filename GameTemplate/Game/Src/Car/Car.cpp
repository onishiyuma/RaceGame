#include "stdafx.h"
#include"CarDefinition.h"
#include "CarPerformance.h"
#include "Car.h"
#include "ModelAssetDefinition.h"

namespace
{
	// 車体の当たり判定のサイズ。
	const Vector3 COLLIDER_SIZE{ 20.0f, 10.0f, 30.0f };

	// 車体の底面から下に地面を探す距離。
	constexpr float GROUND_PROBE_DISTANCE = 5.0f;
}

bool Car::Init(
	const CarDefinition& definition,
	const CarPerformance& performance,
	const ModelAssetDefinition& modelAsset,
	const Vector3& position,
	const Quaternion& rotation)
{
	// 使用する車種定義が不正な場合は初期化しない。
	if (definition.id.empty() || definition.modelAssetId.empty())
	{
		K2_ASSERT(false, "車種定義が不正です。");
		return false;
	}

	m_performance = performance;

	// 車の描画モデルを初期化する。
	if (!m_visual.Init(modelAsset))return false;

	// 座標を取得する前に車体・車両物理を初期化する。
	if (!m_movement.Init(performance, position, rotation))return false;

	//車の当たり判定を初期化する。
	if (!m_collider.Init(COLLIDER_SIZE))return false;

#ifdef K2_DEBUG
	// 微小な接触誤差は許容し、配置ミスと考えられる深い埋まりだけを報告する。
	constexpr float INITIAL_PENETRATION_TOLERANCE = 1.0f;
	const float penetrationDepth =
		m_collider.GetInitialObstaclePenetrationDepth(position, rotation);
	K2_ASSERT(penetrationDepth <= INITIAL_PENETRATION_TOLERANCE,
		"車の初期配置が障害物に埋まっています。\n"
		"ID: %.24s\nPos: (%.1f, %.1f, %.1f)\nDepth: %.2f > %.2f\n",
		definition.id.c_str(), position.x, position.y, position.z,
		penetrationDepth, INITIAL_PENETRATION_TOLERANCE);
#endif

	// 初回の描画に備えて姿勢を反映する。
	const auto& state = m_movement.GetState();

	// 初回の描画に備えて姿勢を反映する。
	m_visual.Update(
		state.position,
		state.rotation
	);

	return true;
}

void Car::Update(const CarInput& input, float deltaTime)
{
	// 現在の車の状態を取得する。
	CarPhysicsState start = m_movement.GetState();

	// 入力から移動予定の位置・回転・速度を計算する。
	CarPhysicsState prediction =
		m_movement.PredictMove(input, deltaTime);

	CarPhysicsState resolvedPrediction = start;

	// 衝突判定が無限に繰り返されることを防ぐ。
	constexpr int MAX_COLLISION_ITERATIONS = 3;

	// 微小な移動量に対する再判定を省略する。
	constexpr float MIN_DISPLACEMENT = 0.0001f;

	for (int i = 0; i < MAX_COLLISION_ITERATIONS; ++i)
	{
		const CarCollisionResult collision =
			m_collider.CheckObstacleCollision(
				start.position,
				start.rotation,
				prediction.position,
				prediction.rotation
			);

		// 衝突結果から移動状態と残りの移動量を計算する。
		const ObstacleResolveResult result =
			m_movement.ResolveObstacleCollision(
				start,
				prediction,
				collision
			);

		resolvedPrediction = result.state;

		// 残りの移動量がなければ衝突判定を終了する。
		if (result.remainingDisplacement.Length()
			<= MIN_DISPLACEMENT)
		{
			break;
		}

		// 補正後の状態を次の移動開始状態とする。
		start = result.state;

		// 残りの移動量から次の移動予定状態を作る。
		prediction = start;
		prediction.position += result.remainingDisplacement;
	}

	// 衝突補正後の位置から走行可能な地面を調べる。
	const GroundContact ground = m_collider.CheckGround(
		resolvedPrediction.position,
		GROUND_PROBE_DISTANCE
	);

	m_movement.ResolveGroundContact(resolvedPrediction, ground);

	// すべての補正が終了した状態を確定する。
	m_movement.CommitMove(resolvedPrediction);

	const CarPhysicsState& state = m_movement.GetState();

	m_visual.Update(
		state.position,
		state.rotation
	);
}

void Car::PostPhysicsUpdate()
{

	const auto& state = m_movement.GetState();

	// 物理計算後の位置・回転を描画に反映する。
	m_visual.Update(
		state.position,
		state.rotation
	);
}

void Car::Render(RenderContext& renderContext)
{
	m_visual.Render(renderContext);
}

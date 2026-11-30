#pragma once
#include "CarInput.h"
#include "CarPerformance.h"
#include "CarPhysicsState.h"
#include "CarVisual.h"
#include "CarMovement.h"
#include "CarCollider.h"

class ModelAssetDefinition;
struct CarDefinition;
class Car
{
public:
	Car() = default;
	~Car() = default;

	bool Init(
		const CarDefinition& definition,
		const CarPerformance& performance,
		const ModelAssetDefinition& modelAsset,
		const Vector3& position,
		const Quaternion& rotation
	);

	void Update(const CarInput& input, float deltaTime);

	// 物理計算後の状態を描画に反映する。
	void PostPhysicsUpdate();

	void Render(RenderContext& renderContext);

	const Vector3& GetPosition() const { return m_movement.GetState().position; }
	const Quaternion& GetRotation() const { return m_movement.GetState().rotation; }

	float GetSpeed() const { return m_speed; }


private:
	float m_speed = 0.0f;

private:
	CarMovement m_movement;
	CarCollider m_collider;
	CarPerformance m_performance;
	CarVisual m_visual;
};
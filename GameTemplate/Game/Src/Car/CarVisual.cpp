#include "stdafx.h"
#include "CarVisual.h"
#include "ModelAssetDefinition.h"

bool CarVisual::Init(const ModelAssetDefinition& modelAsset)
{
	return m_modelInstance.Init(modelAsset);
}

void CarVisual::Update(
	const Vector3& position,
	const Quaternion& rotation)
{
	// 物理状態から車体モデルの姿勢を更新する。
	// Cancel the model's 90-degree X-axis tilt before applying the vehicle pose.
	Quaternion modelCorrection;
	modelCorrection.SetRotationDegX(-90.0f);
	const Quaternion modelRotation = rotation * modelCorrection;
	m_modelInstance.SetTRS(
		position,
		modelRotation,
		Vector3(0.2f, 0.2f, 0.2f)
	);

	m_modelInstance.Update();
}

void CarVisual::Render(RenderContext& renderContext)
{
	m_modelInstance.Draw(renderContext);
}

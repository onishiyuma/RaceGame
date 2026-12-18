#pragma once
#include "Stage/Stage.h"
#include "TreasureBox.h"
#include "Src/Car/Car.h"
#include <vector>

//宝箱マネージャークラス。宝箱はStageが所有するので、ここでは参照だけを持つ。
class TreasureBoxManager
{
public:
	//ステージ上の宝箱を集める。ステージを構築した後に1回呼ぶ。
	void Bind(Stage& stage)
	{
		m_boxes = stage.GetMutableObjectsOfType<TreasureBox>();
	}

	//宝箱への参照を手放す。Stageを破棄する前に呼ぶ。
	void Clear()
	{
		m_boxes.clear();
	}

	//全ての宝箱を更新する。取得できるのは、一番近い宝箱1つだけ。
	void Update(float deltaTime, const Car* playerCar)
	{
		//全ての宝箱の再生成タイマーを進める。
		for (auto* box : m_boxes)
		{
			box->UpdateRespawn(deltaTime);
		}

		//車がいないときは取得判定をしない。
		if (!playerCar) return;

		//取得できる宝箱のうち、一番近い1つを探す。
		TreasureBox* nearest = nullptr;
		float nearestDistance = TreasureBox::PICKUP_DISTANCE;
		for (auto* box : m_boxes)
		{
			if (!box->IsAvailable()) continue;

			const float distance = box->GetDistanceTo(playerCar->GetPosition());
			if (distance > nearestDistance) continue;

			nearest = box;
			nearestDistance = distance;
		}

		//見つかった宝箱だけ取得する。
		if (nearest) nearest->Pickup();
	}

	//現在出ている宝箱の数を取得。
	int GetSpawnCount() const
	{
		int count = 0;
		for (const auto* box : m_boxes)
		{
			if (box->IsAvailable()) { ++count; }
		}
		return count;
	}

private:
	std::vector<TreasureBox*> m_boxes;//ステージ上の宝箱。
};
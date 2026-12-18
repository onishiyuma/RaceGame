#pragma once
#include "Stage/Stage.h"
#include "Coin.h"
#include "Src/Car/Car.h"
#include <vector>

//コインマネージャークラス。コインはStageが所有するので、ここでは参照だけを持つ。
class CoinManager
{
public:
    //ステージ上のコインを集める。ステージを構築した後に1回呼ぶ。
    void Bind(Stage& stage)
    {
        m_coins = stage.GetMutableObjectsOfType<Coin>();
        m_collectedCount = 0;
    }

    //コインへの参照を手放す。Stageを破棄する前に呼ぶ。
    void Clear()
    {
        m_coins.clear();
        m_collectedCount = 0;
    }

    //全てのコインを更新する。範囲内のコインは全て取得する。
    void Update(float deltaTime, const Car* playerCar)
    {
        //全てのコインの再生成タイマーを進める。
        for (auto* coin : m_coins)
        {
            coin->UpdateRespawn(deltaTime);
        }

        //車がいないときは取得判定をしない。
        if (!playerCar) return;

        for (auto* coin : m_coins)
        {
            if (!coin->IsAvailable()) continue;
            if (coin->GetDistanceTo(playerCar->GetPosition()) > Coin::COLLECT_DISTANCE) continue;

            coin->Collect();
            ++m_collectedCount;
        }
    }

    //取得したコインの数。
    int GetCollectedCount() const
    {
        return m_collectedCount;
    }

    //ステージ上のコインの総数。
    int GetTotalCount() const
    {
        return static_cast<int>(m_coins.size());
    }

private:
    std::vector<Coin*> m_coins;//ステージ上のコイン。
    int m_collectedCount = 0;//取得したコインの数。
};
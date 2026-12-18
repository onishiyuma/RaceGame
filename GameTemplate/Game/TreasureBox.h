#pragma once
#include "Stage/StageObject.h"

class TreasureBox : public StageObject
{
protected:
    bool OnInit(const nlohmann::json& properties) override;

public:
    static constexpr float PICKUP_DISTANCE = 40.0f;//取得できる距離。

    //再生成タイマーの更新。消えている間だけ効く。
    void UpdateRespawn(float deltaTime);

    //指定した位置までの距離を返す。
    float GetDistanceTo(const Vector3& position) const;

    //取得する。消して、再生成タイマーをセットする。
    void Pickup();

    //取得できる状態か。消えている間はfalse。
    bool IsAvailable() const
    {
        return m_remaining <= 0.0f;
    }

private:
    float m_remaining = 0.0f;//再生成までの残り時間。0なら出ている。
	
};

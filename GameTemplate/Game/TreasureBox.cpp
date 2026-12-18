#include "stdafx.h"
#include "TreasureBox.h"

namespace
{
    constexpr float RESPAWN_SECONDS = 3.0f;//再生成までの時間(秒)。
}

bool TreasureBox::OnInit(const nlohmann::json& properties)
{
    // ここに来た時点で、親クラスがモデルを用意している。
    if (!m_stageModel) return false;

    //宝箱が寝ているので、起こす向きに回転させる。(向きが違えば、軸や符号を変える)
    Quaternion standUp;
    standUp.SetRotationDegX(-90.0f);
    //宝箱の大きさを変更
    Vector3 scale;
	scale = Vector3(2.0f, 2.0f, 2.0f);
 
	m_stageModel->SetTRS(
		GetPosition(),
		standUp,
		scale
	);

	m_stageModel->UpdateTransform();
	


    // ① で登録した閉じるアニメーションを一度再生する。
    return PlayAnimation("Close");
}

void TreasureBox::UpdateRespawn(float deltaTime)
{
    //出ているときは何もしない。
    if (IsAvailable()) return;

    //消えているときは、再生成タイマーを減らす。
    m_remaining -= deltaTime;
    if (m_remaining <= 0.0f)
    {
        //時間になったら、同じ場所にもう一度出す。
        m_remaining = 0.0f;
        SetActive(true);
    }
}

float TreasureBox::GetDistanceTo(const Vector3& position) const
{
    //宝箱から指定位置までの距離。
    return (position - GetPosition()).Length();
}

void TreasureBox::Pickup()
{
    //取得したので消して、再生成タイマーをセットする。
    m_remaining = RESPAWN_SECONDS;
    SetActive(false);

    //TODO:接触した車に報酬を1回渡す(アイテム抽選・アイテムスロットの仕様書で決める)。
}
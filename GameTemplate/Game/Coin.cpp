#include "stdafx.h"
#include "Coin.h"

namespace
{
    constexpr float RESPAWN_SECONDS = 3.0f;//再生成までの時間(秒)。
}

bool Coin::OnInit(const nlohmann::json& properties)
{
    // ここに来た時点で、親クラスがモデルを用意している。
    if (!m_stageModel) return false;

    // 最初から出しておく。
    m_remaining = 0.0f;
    SetActive(true);

    // コインの大きさを変更
	Vector3 scale;
    scale = Vector3(10.0f, 10.0f, 10.0f);

    m_stageModel->SetTRS(
        GetPosition(),
        GetRotation(),
        scale
    );

    m_stageModel->UpdateTransform();


    return true;
}

void Coin::UpdateRespawn(float deltaTime)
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

float Coin::GetDistanceTo(const Vector3& position) const
{
    //コインから指定位置までの距離。
    return (position - GetPosition()).Length();
}

void Coin::Collect()
{
    //取得したので消して、再生成タイマーをセットする。
    m_remaining = RESPAWN_SECONDS;
    SetActive(false);
}
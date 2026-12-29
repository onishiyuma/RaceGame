#include "stdafx.h"
#include "InGameHUD.h"

InGameHUD::~InGameHUD()
{
	UIManager::GetInstance()->DeleteUI(&m_line);
	for (int i = 0; i < enDisplayHUD_Num; i++)
	{
		DeleteGO(m_itemBox[i]);
		DeleteGO(m_coinCount[i]);
		DeleteGO(m_lapCount[i]);
		DeleteGO(m_ranking[i]);
	}
}

/*開始処理。*/
bool InGameHUD::Start()
{
	GamePad gamePad;
	if (gamePad.GetPadState(enGamePad_2P) == GamePad::EnXInputPadState::Connect)
	{
		m_isTwoPlayersLayout = true;
	}

	/*1人プレイ用のレイアウト。*/
	if (!m_isTwoPlayersLayout)
	{
		m_itemBox[enDisplayHUD_1P] = NewGO<ItemBoxUI>(0, "itemBoxUI");
		m_coinCount[enDisplayHUD_1P] = NewGO<CoinCount>(0, "coinCount");
		m_lapCount[enDisplayHUD_1P] = NewGO<LapCount>(0, "lapCount");
		m_ranking[enDisplayHUD_1P] = NewGO<Ranking>(0, "ranking");
		m_ranking[enDisplayHUD_1P]->SetTargetPlayer(Ranking::enPlayer_1P);
		m_ranking[enDisplayHUD_1P]->PushPlayerData(Ranking::enPlayer_1P);

		for (int i = 0; i < 6; i++)
		{
			m_ranking[enDisplayHUD_1P]->PushPlayerData(Ranking::enPlayer_CPU1 + i);
		}
	}
	/*2人プレイ用のレイアウト。*/
	else
	{
		m_line.Init("Assets/UI/line.dds", 1920, 1080);
		m_line.Update();
		UIManager::GetInstance()->AddUI(&m_line);

		for (int i = 0; i<enDisplayHUD_Num; i++)
		{
			m_itemBox[i] = NewGO<ItemBoxUI>(0, "itemBoxUI");
			m_itemBox[i]->SetTwoPlayersLayout(i);

			m_coinCount[i] = NewGO<CoinCount>(0, "coinCount");
			m_coinCount[i]->SetTwoPlayersLayout(i);

			m_lapCount[i] = NewGO<LapCount>(0, "lapCount");
			m_lapCount[i]->SetTwoPlayersLayout(i);

			m_ranking[i] = NewGO<Ranking>(0, "ranking");
			m_ranking[i]->SetTwoPlayersLayout(i);
		}

		m_ranking[enDisplayHUD_1P]->SetTargetPlayer(Ranking::enPlayer_1P);
		m_ranking[enDisplayHUD_1P]->PushPlayerData(Ranking::enPlayer_1P);
		m_ranking[enDisplayHUD_1P]->PushPlayerData(Ranking::enPlayer_2P);

		m_ranking[enDisplayHUD_2P]->SetTargetPlayer(Ranking::enPlayer_2P);
		m_ranking[enDisplayHUD_2P]->PushPlayerData(Ranking::enPlayer_2P);
		m_ranking[enDisplayHUD_2P]->PushPlayerData(Ranking::enPlayer_1P);

		for (int i = 0; i < 6; i++)
		{
			m_ranking[enDisplayHUD_1P]->PushPlayerData(Ranking::enPlayer_CPU1 + i);
			m_ranking[enDisplayHUD_2P]->PushPlayerData(Ranking::enPlayer_CPU1 + i);
		}
	}
	return true;
}

/*更新処理。*/
void InGameHUD::Update()
{

}

/*HUDのアクティブ化。*/
void InGameHUD::ActiveHUD()
{
	for (int i = 0; i < enDisplayHUD_Num; i++)
	{
		if(m_itemBox[i] != nullptr) m_itemBox[i]->EnableDrawingUI();
		if(m_coinCount[i] != nullptr) m_coinCount[i]->EnableDrawingUI();
		if(m_lapCount[i] != nullptr) m_lapCount[i]->EnableDrawingUI();
		if(m_ranking[i] != nullptr) m_ranking[i]->EnableDrawingUI();
	}
}

/*HUDの非アクティブ化。*/
void InGameHUD::DeactiveHUD()
{
	for (int i = 0; i < enDisplayHUD_Num; i++)
	{
		if (m_itemBox[i] != nullptr) m_itemBox[i]->DisableDrawingUI();
		if (m_coinCount[i] != nullptr) m_coinCount[i]->DisableDrawingUI();
		if (m_lapCount[i] != nullptr) m_lapCount[i]->DisableDrawingUI();
		if (m_ranking[i] != nullptr) m_ranking[i]->DisableDrawingUI();
	}
}
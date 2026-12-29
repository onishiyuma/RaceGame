#include "stdafx.h"
#include "Ranking.h"

Ranking::~Ranking()
{
	for (int i = 0; i < enRank_Num; i++)
	{
		UIManager::GetInstance()->DeleteUI(&m_rank[i]);
	}
}

/*開始処理。*/
bool Ranking::Start()
{
	/*UIの初期化。*/
	InitUI();

	return true;
}

/*更新処理。*/
void Ranking::Update()
{
	/*ランキングの更新処理。*/
	UpdateRanking();

	if (m_isDrawingUI)
	{
		/*表示の更新処理。*/
		UpdateDisplay();
	}
}

/*UIの初期化。*/
void Ranking::InitUI()
{
	for (int i = 0; i < enRank_Num; i++)
	{
		/*ランキングの初期化。*/
		InitRank((EnRank)i);
	}
}

/*ランクの初期化。*/
void Ranking::InitRank(EnRank rank)
{

	m_rank[rank].Init(m_rankingFilePath[rank].c_str(), 1920, 1080);
	if (m_layoutToPlayer != ONE_PLAYER)
	{
		if (m_layoutToPlayer == TWO_PLAYERS_LAYER_1P)
		{
			m_rank[rank].SetPosition({ -100.0f,-330.0f,0.0f });
			m_rank[rank].SetScale({ 0.25f,0.25f,1.0f });
		}
		else if (m_layoutToPlayer == TWO_PLAYERS_LAYER_2P)
		{
			m_rank[rank].SetPosition({ 680.0f,-330.0f,0.0f });
			m_rank[rank].SetScale({ 0.25f,0.25f,1.0f });
		}
	}
	else
	{
		m_rank[rank].SetPosition({ 630.0f,-320.0f,0.0f });
		m_rank[rank].SetScale({ 0.4f,0.4f,1.0f });
	}
	m_rank[rank].DisableDraw();
	m_rank[rank].Update();

	/*UIマネージャーに追加。*/
	UIManager::GetInstance()->AddUI(&m_rank[rank]);
}

/*ランキングの更新処理。*/
void Ranking::UpdateRanking()
{
	std::stable_sort(m_playerDatas.begin(), m_playerDatas.end(), [](const PlayerData& a, const PlayerData& b) {
		return a.progress > b.progress;
	});

	const auto target = std::find_if(
		m_playerDatas.begin(),
		m_playerDatas.end(),
		[this](const PlayerData& playerData) {
			return m_targetPlayer == playerData.playerType;
		});

	if (target != m_playerDatas.end())
	{
		const auto rank = std::distance(m_playerDatas.begin(), target);
		if (rank < enRank_Num)
		{
			m_currentRanking = static_cast<EnRank>(rank);
		}
	}
}

/*表示の更新処理。*/
void Ranking::UpdateDisplay()
{
	for (int i = 0; i < enRank_Num; i++)
	{
		if (m_currentRanking == i)
		{
			m_rank[i].EnableDraw();
		}
		else
		{
			m_rank[i].DisableDraw();
		}
	}
}

/*UIの描画の有効化。*/
void Ranking::EnableDrawingUI()
{
	for (int i = 0; i < enRank_Num; i++)
	{
		if (m_currentRanking == i)
		{
			UIManager::GetInstance()->EnableDrawUI(&m_rank[i]);
		}
		else
		{
			UIManager::GetInstance()->DisableDrawUI(&m_rank[i]);
		}
	}
	m_isDrawingUI = true;
}

/*UIの描画の無効化。*/
void Ranking::DisableDrawingUI()
{
	for (int i = 0; i < enRank_Num; i++)
	{
		UIManager::GetInstance()->DisableDrawUI(&m_rank[i]);
	}
	m_isDrawingUI = false;
}
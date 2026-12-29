#include "stdafx.h"
#include "LapCount.h"

LapCount::~LapCount()
{
	UIManager::GetInstance()->DeleteUI(&m_frame);
	for (int i = 0; i < enCount_Num; i++)
	{
		UIManager::GetInstance()->DeleteUI(&m_lapCount[i]);
	}
}

/*開始処理。*/
bool LapCount::Start()
{
	/*UIの初期化。*/
	InitUI();

	return true;
}

/*更新処理。*/
void LapCount::Update()
{
	if (m_isDrawingUI)
	{
		/*表示の更新処理。*/
		UpdateDisplay();
	}
}

/*UIの初期化。*/
void LapCount::InitUI()
{
	/*枠の初期化。*/
	InitFrame();

	for (int i = 0; i < enCount_Num; i++)
	{
		/*ラップカウントの初期化。*/
		InitLapCount((EnCount)i);
	}
}

/*枠の初期化。*/
void LapCount::InitFrame()
{
	m_frame.Init("Assets/UI/inGame/rapCount/rapCountBack.dds", 1920, 1080);
	if (m_layoutToPlayer != ONE_PLAYER)
	{
		if (m_layoutToPlayer == TWO_PLAYERS_LAYER_1P)
		{
			m_frame.SetPosition({ -520.0f,-350.0f,0.0f });
			m_frame.SetScale({ 0.25f,0.25f,1.0f });
		}
		else if (m_layoutToPlayer == TWO_PLAYERS_LAYER_2P)
		{
			m_frame.SetPosition({ 295.0f,-350.0f,0.0f });
			m_frame.SetScale({ 0.25f,0.25f,1.0f });
		}
	}
	else
	{
		m_frame.SetPosition({ -365.0f,-350.0f,0.0f });
		m_frame.SetScale({ 0.4f,0.4f,1.0f });
	}
	m_frame.Update();

	/*UIマネージャーに追加。*/
	UIManager::GetInstance()->AddUI(&m_frame);
}

/*ラップカウントの初期化。*/
void LapCount::InitLapCount(EnCount count)
{
	m_lapCount[count].Init(m_lapCountFilePath[count].c_str(), 1920, 1080);
	if (m_layoutToPlayer != ONE_PLAYER)
	{
		if (m_layoutToPlayer == TWO_PLAYERS_LAYER_1P)
		{
			m_lapCount[count].SetPosition({ -535.0f,-350.0f,0.0f });
			m_lapCount[count].SetScale({ 0.35f,0.35f,1.0f });
		}
		else if (m_layoutToPlayer == TWO_PLAYERS_LAYER_2P)
		{
			m_lapCount[count].SetPosition({ 280.0f,-350.0f,0.0f });
			m_lapCount[count].SetScale({ 0.35f,0.35f,1.0f });
		}
	}
	else
	{
		m_lapCount[count].SetPosition({ -385.0f,-350.0f,0.0f });
		m_lapCount[count].SetScale({ 0.5f,0.5f,1.0f });
	}
	m_lapCount[count].DisableDraw();
	m_lapCount[count].Update();

	/*UIマネージャーに追加。*/
	UIManager::GetInstance()->AddUI(&m_lapCount[count]);
}

/*表示の更新処理。*/
void LapCount::UpdateDisplay()
{
	for (int i = 0; i < enCount_Num; i++)
	{
		if (m_currentLap == i + 1)
		{
			m_lapCount[i].EnableDraw();
		}
		else
		{
			m_lapCount[i].DisableDraw();
		}
	}
}

/*UIの描画の有効化。*/
void LapCount::EnableDrawingUI()
{
	UIManager::GetInstance()->EnableDrawUI(&m_frame);
	for (int i = 0; i < enCount_Num; i++)
	{
		if (m_currentLap == i + 1)
		{
			UIManager::GetInstance()->EnableDrawUI(&m_lapCount[i]);
		}
		else
		{
			UIManager::GetInstance()->DisableDrawUI(&m_lapCount[i]);
		}
	}
	m_isDrawingUI = true;
}

/*UIの描画の無効化。*/
void LapCount::DisableDrawingUI()
{
	UIManager::GetInstance()->DisableDrawUI(&m_frame);
	for (int i = 0; i < enCount_Num; i++)
	{
		UIManager::GetInstance()->DisableDrawUI(&m_lapCount[i]);
	}
	m_isDrawingUI = false;
}
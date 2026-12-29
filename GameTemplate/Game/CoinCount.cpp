#include "stdafx.h"
#include "CoinCount.h"

CoinCount::~CoinCount()
{
	UIManager::GetInstance()->DeleteUI(&m_frame);
	for (int i = 0; i < enPlace_Num; i++)
	{
		for (int j = 0; j < enCount_Num; j++)
		{
			if (i == enPlace_Ten && j >= enCount_Two) { continue; }

			UIManager::GetInstance()->DeleteUI(&m_count[i][j]);
		}
	}
}

/*開始処理。*/
bool CoinCount::Start()
{
	/*UIの初期化。*/
	InitUI();

	return true;
}

/*更新処理。*/
void CoinCount::Update()
{
	/*カウントを表示するための計算。*/
	CalcCountDisplayData();

	if (m_isDrawingUI)
	{
		/*表示の更新処理。*/
		UpdateDisplay();
	}
}

/*UIの初期化。*/
void CoinCount::InitUI()
{
	/*枠の初期化。*/
	InitFrame();

	for (int i = 0; i < enPlace_Num; i++)
	{
		for (int j = 0; j < enCount_Num; j++)
		{
			if (i == enPlace_Ten && j >= enCount_Two) { continue; }

			/*カウントの初期化。*/
			InitCount((EnPlace)i, (EnCount)j, i);
		}
	}
}

/*枠の初期化。*/
void CoinCount::InitFrame()
{
	m_frame.Init("Assets/UI/inGame/coinCount/coinCountBack.dds", 1920, 1080);
	if (m_layoutToPlayer != ONE_PLAYER)
	{
		if (m_layoutToPlayer == TWO_PLAYERS_LAYER_1P)
		{
			m_frame.SetPosition({ -685.0f,-350.0f,0.0f });
			m_frame.SetScale({ 0.25f,0.25f,1.0f });
		}
		else if (m_layoutToPlayer == TWO_PLAYERS_LAYER_2P)
		{
			m_frame.SetPosition({ 130.0f,-350.0f,0.0f });
			m_frame.SetScale({ 0.25f,0.25f,1.0f });
		}
	}
	else
	{
		m_frame.SetPosition({ -630.0f ,-350.0f,0.0f });
		m_frame.SetScale({ 0.4f,0.4f,1.0f });
	}
	m_frame.Update();

	/*UIマネージャーに追加。*/
	UIManager::GetInstance()->AddUI(&m_frame);
}

/*カウントの初期化。*/
void CoinCount::InitCount(EnPlace place, EnCount count, int placeIndex)
{
	m_count[place][count].Init(m_countFilePath[count].c_str(), 1920, 1080);
	if (m_layoutToPlayer != ONE_PLAYER)
	{
		if (m_layoutToPlayer == TWO_PLAYERS_LAYER_1P)
		{
			m_count[place][count].SetPosition({ -675.0f + (27.5f * placeIndex),-360.0f,0.0f });
			m_count[place][count].SetScale({ 0.25f,0.25f,1.0f });
		}
		else if (m_layoutToPlayer == TWO_PLAYERS_LAYER_2P)
		{
			m_count[place][count].SetPosition({ 140.0f + (27.5f * placeIndex),-360.0f,0.0f });
			m_count[place][count].SetScale({ 0.25f,0.25f,1.0f });
		}
	}
	else
	{
		m_count[place][count].SetPosition({ -615.0f + (45.0f * placeIndex),-365.0f,0.0f });
		m_count[place][count].SetScale({ 0.4f,0.4f,1.0f });
	}
	m_count[place][count].DisableDraw();
	m_count[place][count].Update();

	/*UIマネージャーに追加。*/
	UIManager::GetInstance()->AddUI(&m_count[place][count]);
}

/*カウントを表示するための計算。*/
void CoinCount::CalcCountDisplayData()
{
	m_countDisplayManager.clear();					 /*カウントUIのデータを管理するクラスをリセット。*/

	/*十の位を算出するための計算。*/
	int ten = ((int)m_getCoin % 100) / 10;

	/*一の位を算出するための計算。*/
	int one = (int)m_getCoin % 10;

	/*カウントUIUIのデータの格納。*/
	m_countDisplayManager.push_back((EnCount)ten);
	m_countDisplayManager.push_back((EnCount)one);
}

/*表示の更新処理。*/
void CoinCount::UpdateDisplay()
{
	for (int i = 0; i < enPlace_Num; i++)
	{
		for (int j = 0; j < enCount_Num; j++)
		{
			if (i == enPlace_Ten && j >= enCount_Two) { continue; }

			if (m_countDisplayManager[i] == j)
			{
				if (m_countDisplayManager[enPlace_Ten] > 1) { continue; }
				m_count[i][j].EnableDraw();
				if (m_getCoin >= 10) { m_count[i][j].SetMulColor({ 1.0f,1.0f,0.0f,1.0f }); }
			}
			else
			{
				m_count[i][j].DisableDraw();
				m_count[i][j].SetMulColor({ 1.0f,1.0f,1.0f,1.0f });
			}
		}
	}
}

/*UIの描画の有効化。*/
void CoinCount::EnableDrawingUI()
{
	UIManager::GetInstance()->EnableDrawUI(&m_frame);
	for (int i = 0; i < enPlace_Num; i++)
	{
		for (int j = 0; j < enCount_Num; j++)
		{
			if (i == enPlace_Ten && j >= enCount_Two) { continue; }

			if (m_countDisplayManager[i] == j)
			{
				UIManager::GetInstance()->EnableDrawUI(&m_count[i][j]);
			}
			else
			{
				UIManager::GetInstance()->DisableDrawUI(&m_count[i][j]);
			}
		}
	}
	m_isDrawingUI = true;
}

/*UIの描画の無効化。*/
void CoinCount::DisableDrawingUI()
{
	UIManager::GetInstance()->DisableDrawUI(&m_frame);
	for (int i = 0; i < enPlace_Num; i++)
	{
		for (int j = 0; j < enCount_Num; j++)
		{
			if (i == enPlace_Ten && j >= enCount_Two) { continue; }
			UIManager::GetInstance()->DisableDrawUI(&m_count[i][j]);
		}
	}
	m_isDrawingUI = false;
}
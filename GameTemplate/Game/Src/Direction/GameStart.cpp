#include "stdafx.h"
#include "GameStart.h"

namespace {
	const int FIRST_COUNT = 0;/*最初のカウント。*/

	const int END_COUNT = GameStart::enCountDown_Num - 1;/*最後のカウント。*/
}

GameStart::~GameStart()
{
	for (int i = 0; i < enCountDown_Num; i++)
	{
		UIManager::GetInstance()->DeleteUI(&m_countDown[i]);
	}
}

/*開始処理。*/
bool GameStart::Start()
{
	/*UIの初期化。*/
	InitUI();
	
	/*アニメーションの初期化。*/
	InitAnimation();

	return true;
}

/*更新処理。*/
void GameStart::Update()
{
	/*透明度を変えるアニメーションの更新処理。。*/
	m_alphaAnimation->Update();

	/*透明度を変えるアニメーションの再生が終了したか？。*/
	if (m_alphaAnimation->IsEnd())
	{
		if (m_currentCountDown != END_COUNT)
		{
			ChangeAlphaAnimationData();
		}
		else
		{
			m_isEndCountDown = true;
		}
	}
}

/*UIの初期化。*/
void GameStart::InitUI()
{
	for (int i = 0; i < enCountDown_Num; i++)
	{
		/*カウントダウンの初期化。*/
		InitCountDown((EnCountDown)i);
	}
}

/*カウントダウンの初期化。*/
void GameStart::InitCountDown(EnCountDown countDown)
{
	m_countDown[countDown].Init(m_countDownFilePath[countDown].c_str(), 1920, 1080);
	m_countDown[countDown].SetPosition({ 0.0f,0.0f,0.0f });
	m_countDown[countDown].SetScale({ 0.8f,0.8f,1.0f });
	m_countDown[countDown].SetMulColor({ 1.0f,1.0f,1.0f,0.0f });
	m_countDown[countDown].Update();

	/*UIマネージャーに追加。*/
	UIManager::GetInstance()->AddUI(&m_countDown[countDown]);
}

/*アニメーションの初期化。*/
void GameStart::InitAnimation()
{
	/*透明度を変えるアニメーションの初期化。*/
	InitAlphaAnimation();
}

/*透明度を変えるアニメーションの初期化。*/
void GameStart::InitAlphaAnimation()
{
	m_alphaAnimation = std::make_unique<AlphaUIAnimation>();
	m_alphaAnimation->SetRender(&m_countDown[FIRST_COUNT]).SetRelativeAlpha(1.0f);
}

/*透明度を変えるアニメーションの情報の切り替え。*/
void GameStart::ChangeAlphaAnimationData()
{
	m_alphaAnimation->Reset();

	EnCountDown nextCountDown = static_cast<EnCountDown>(static_cast<int>(m_currentCountDown + 1));
	m_currentCountDown = nextCountDown;

	if (nextCountDown == enCountDown_Go)
	{
		m_isGo = true;
	}

	m_alphaAnimation->SetRender(&m_countDown[nextCountDown]);
}
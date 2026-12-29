#include "stdafx.h"
#include "GameEnd.h"

GameEnd::~GameEnd()
{
	UIManager::GetInstance()->DeleteUI(&m_finish);
}

/*開始処理。*/
bool GameEnd::Start()
{
	/*UIの初期化。*/
	InitUI();
	
	/*アニメーションの初期化。*/
	InitAnimation();

	return true;
}

/*更新処理。*/
void GameEnd::Update()
{
	/*大きくするアニメーションの更新処理。*/
	m_scaleUpAnimation->Update();
	/*透明度を変えるアニメーションの更新処理。。*/
	m_alphaAnimation->Update();

	/*透明度を変えるアニメーションの再生が終了したか？。*/
	if (m_alphaAnimation->IsEnd())
	{
		/*このアニメーションは逆再生していないか？*/
		if (!m_alphaAnimation->IsReverse())
		{
			/*透明度を変えるアニメーションの情報の切り替え。*/
			ChangeAlphaAnimationData();
		}
		/*このアニメーションは逆再生しているか？*/
		else
		{
			DeleteGO(this);
		}
	}
}

/*UIの初期化。*/
void GameEnd::InitUI()
{
	/*フィニッシュの初期化。*/
	InitFinish();
}

/*フィニッシュの初期化。*/
void GameEnd::InitFinish()
{
	m_finish.Init("Assets/UI/inGame/gameCount/count_Finish.dds", 1920, 1080);
	m_finish.SetPosition({ 0.0f,0.0f,0.0f });
	m_finish.SetScale({ 0.2f,0.2f,1.0f });
	m_finish.SetMulColor({ 1.0f,1.0f,1.0f,0.0f });
	m_finish.Update();

	/*UIマネージャーに追加。*/
	UIManager::GetInstance()->AddUI(&m_finish);
}

/*アニメーションの初期化。*/
void GameEnd::InitAnimation()
{
	/*大きくするアニメーションの初期化。*/
	InitScaleUpAnimation();

	/*透明度を変えるアニメーションの初期化。*/
	InitAlphaAnimation();
}

/*大きくするアニメーションの初期化。*/
void GameEnd::InitScaleUpAnimation()
{
	m_scaleUpAnimation = std::make_unique<ScaleUIAnimation>();
	m_scaleUpAnimation->SetRender(&m_finish).SetPlaySpeed(2.0f).SetRelativeScale(0.6f);
}

/*透明度を変えるアニメーションの初期化。*/
void GameEnd::InitAlphaAnimation()
{
	m_alphaAnimation = std::make_unique<AlphaUIAnimation>();
	m_alphaAnimation->SetRender(&m_finish).SetEndDelayTime(0.5f).SetRelativeAlpha(1.0f);
}

/*透明度を変えるアニメーションの情報の切り替え。*/
void GameEnd::ChangeAlphaAnimationData()
{
	m_alphaAnimation->EnableReverse();
}
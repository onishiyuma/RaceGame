#include "stdafx.h"
#include "TitleScene.h"
#include "SoundOption.h"
#include "Scene/SceneManager.h"
#include "Scene/RaceScene.h"

namespace {
	const Vector4 SELECT_ICON_APLHA = { 1.0f,1.0f,1.0f,1.0f };/*選択されているアイコンの透明度。*/

	const Vector4 NOT_SELECT_ICON_APLHA = { 1.0f,1.0f,1.0f,0.5f };/*選択されていないアイコンの透明度。*/

	const int END_TITLE_SCENE_UI = TitleScene::enTitleSceneUI_Num - 1;/*タイトルシーンでのUIの最後尾。*/
}

TitleScene::~TitleScene()
{
	UIManager::GetInstance()->DeleteUI(&m_titleBackGround);
	UIManager::GetInstance()->DeleteUI(&m_titleLogo);
	UIManager::GetInstance()->DeleteUI(&m_titleLogoAnimation);
	UIManager::GetInstance()->DeleteUI(&m_titleCar);
	UIManager::GetInstance()->DeleteUI(&m_titleOption[enModeSelect_GameMode]);
	UIManager::GetInstance()->DeleteUI(&m_titleOption[enModeSelect_SoundOption]);
	UIManager::GetInstance()->DeleteUI(&m_selectBackGround);
	UIManager::GetInstance()->DeleteUI(&m_playerIcon[enPlayerSelect_OnePlayer]);
	UIManager::GetInstance()->DeleteUI(&m_playerIcon[enPlayerSelect_TwoPlayer]);
	UIManager::GetInstance()->DeleteUI(&m_stageIcon[enStageSelect_Stage1]);
	UIManager::GetInstance()->DeleteUI(&m_stageIcon[enStageSelect_Stage2]);
	UIManager::GetInstance()->DeleteUI(&m_frame);
	UIManager::GetInstance()->DeleteUI(&m_aButton);
	UIManager::GetInstance()->DeleteUI(&m_bButton);
	DeleteGO(m_soundOption);
	DeleteGO(GameSoundEngine::GetInstance()->GetSoundInstance(BGMList_Title));
}

bool TitleScene::OnLoad()
{
	/*UIの初期化。*/
	InitUI();

	/*アニメーションの初期化。*/
	InitAnimation();

	m_soundOption = NewGO<SoundOption>(0, "soundOption");

	GameSoundEngine::GetInstance()->PlayBGM(BGMList_Title, 2.0f);

	return true;
}

bool TitleScene::OnInit()
{
	FadeManager::GetInstance()->ChangeFade(FadeManager::enFade_In, 2.0f);

	return true;
}

void TitleScene::OnUpdate(float deltaTime)
{
	/*ロードしている場合は処理しない。*/
	if (LoadingUI::GetInstance()->IsLoading())
	{
		/*フェードアウトが終了したら処理する。*/
		if (FadeManager::GetInstance()->IsEnd(FadeManager::enFade_Out))
		{
			/*3.0秒経過したら処理する。*/
			if (m_delayTime.Execute(3.0f))
			{
				/*シーンの切り替え。*/
				auto sceneManager = GetSceneManager();
				if (sceneManager) {
					sceneManager->ChangeScene(std::make_unique<RaceScene>());
				}
			}
		}
		return;
	}
	
	if (!m_isEndStartDirection)
	{
		UpdateStartDirection();
		return;
	}

	if (m_isAlphaAnimation)
	{
		/*透明度を変えるアニメーションの更新処理。*/
		UpdateAlphaAnimation();
	}
	else if (m_isDecision) 
	{
		/*決定アニメーションの更新処理。*/
		UpdateDecisionAnimation();
	}
	/*決定されていなければ。*/
	else
	{
		/*プレイヤー側の操作。*/
		Operation();
	}
}

/*UIの初期化。*/
void TitleScene::InitUI()
{
	/*タイトル背景の初期化。*/
	InitTitleBackGround();

	/*タイトルロゴの初期化。*/
	InitTitleLogo();

	/*タイトルカーの初期化。*/
	InitTitleCar();

	/*タイトル選択の初期化。*/
	InitTitleOption();

	/*選択背景の初期化。*/
	InitSelectBackGround();

	/*プレイヤーアイコンの初期化。*/
	InitPlayerIcon();

	/*ステージアイコンの初期化。*/
	InitStageIcon();

	/*選択枠の初期化。*/
	InitFrame();

	/*Aボタンの初期化。*/
	InitAbutton();
	
	/*Bボタンの初期化。*/
	InitBButton();
}

/*タイトル背景の初期化。*/
void TitleScene::InitTitleBackGround()
{
	/*初期化。*/
	m_titleBackGround.Init("Assets/UI/Title/titleBack.dds", FRAME_BUFFER_W, FRAME_BUFFER_H);
	/*更新処理。*/
	m_titleBackGround.Update();
	/*UIマネージャーに追加。*/
	UIManager::GetInstance()->AddUI(&m_titleBackGround, 1);
}

/*タイトルロゴの初期化。*/
void TitleScene::InitTitleLogo()
{
	/*初期化。*/
	m_titleLogo.Init("Assets/UI/Title/titleLogo.dds", 1920, 1080);
	//m_titleLogo.Init("Assets/UI/Title/titleLogo.dds", 1920, 1080);
	/*位置設定。*/
	m_titleLogo.SetPosition({-150.0f,175.0f,0.0f});
	/*大きさ設定。*/
	m_titleLogo.SetScale({0.7f,0.7f,1.0f});
	/*乗算色設定。*/
	m_titleLogo.SetMulColor({ 1.0f,1.0f,1.0f,0.0f });
	/*更新処理。*/
	m_titleLogo.Update();
	/*UIマネージャーに追加。*/
	UIManager::GetInstance()->AddUI(&m_titleLogo, 1);

	for (int i = 0; i < 9; i++)
	{
		/*初期化。*/
		m_titleLogoAnimation.Init(m_titleLogoFilePath[i].c_str(), 1920, 1080);
	}

	//m_titleLogo.Init("Assets/UI/Title/titleLogo.dds", 1920, 1080);
	/*位置設定。*/
	m_titleLogoAnimation.SetPosition({ 50.0f,175.0f,0.0f });
	/*大きさ設定。*/
	m_titleLogoAnimation.SetScale({ 0.7f,0.7f,1.0f });
	/*描画無効化。*/
	m_titleLogoAnimation.DisableDraw();
	/*再生速度設定。*/
	m_titleLogoAnimation.SetPlaySpeed(10.0f);
	UIManager::GetInstance()->AddUI(&m_titleLogoAnimation, 1);
}

/*タイトルカーの初期化。*/
void TitleScene::InitTitleCar()
{
	/*初期化。*/
	m_titleCar.Init("Assets/UI/Title/titleCar.dds", 1920, 1080);
	/*位置設定。*/
	m_titleCar.SetPosition({ 0.0f,100.0f,0.0f });
	/*大きさ設定。*/
	m_titleCar.SetScale({ 0.0f,0.0f,1.0f });
	/*更新処理。*/
	m_titleCar.Update();
	/*UIマネージャーに追加。*/
	UIManager::GetInstance()->AddUI(&m_titleCar, 1);
}

/*タイトル選択の初期化。*/
void TitleScene::InitTitleOption()
{
	/*初期化。*/
	m_titleOption[enModeSelect_GameMode].Init("Assets/UI/Title/titlePlay.dds", 1920, 1080);
	/*位置設定。*/
	m_titleOption[enModeSelect_GameMode].SetPosition({ 0.0f,-100.0f,0.0f });
	/*大きさ設定。*/
	m_titleOption[enModeSelect_GameMode].SetScale({ 0.5f,0.5f,1.0f });
	/*描画無効化。*/
	m_titleOption[enModeSelect_GameMode].DisableDraw();
	/*更新処理。*/
	m_titleOption[enModeSelect_GameMode].Update();
	/*UIマネージャーに追加。*/
	UIManager::GetInstance()->AddUI(&m_titleOption[enModeSelect_GameMode], 1);

	/*初期化。*/
	m_titleOption[enModeSelect_SoundOption].Init("Assets/UI/Title/titleSound.dds", 1920, 1080);
	/*位置設定。*/
	m_titleOption[enModeSelect_SoundOption].SetPosition({ 0.0f,-250.0f,0.0f });
	/*大きさ設定。*/
	m_titleOption[enModeSelect_SoundOption].SetScale({ 0.5f,0.5f,1.0f });
	/*描画無効化。*/
	m_titleOption[enModeSelect_SoundOption].DisableDraw();
	/*更新処理。*/
	m_titleOption[enModeSelect_SoundOption].Update();
	/*UIマネージャーに追加。*/
	UIManager::GetInstance()->AddUI(&m_titleOption[enModeSelect_SoundOption], 1);
}

/*選択背景の初期化。*/
void TitleScene::InitSelectBackGround()
{
	/*初期化。*/
	m_selectBackGround.Init("Assets/UI/outGame/back.dds", FRAME_BUFFER_W, FRAME_BUFFER_H);
	/*描画無効化。*/
	m_selectBackGround.DisableDraw();
	/*更新処理。*/
	m_selectBackGround.Update();
	/*UIマネージャーに追加。*/
	UIManager::GetInstance()->AddUI(&m_selectBackGround);
}

/*プレイヤーアイコンの初期化。*/
void TitleScene::InitPlayerIcon()
{
	/*初期化。*/
	m_playerIcon[enPlayerSelect_OnePlayer].Init("Assets/UI/outGame/playerSelect/onePeople.dds", 1920, 1080);
	/*位置設定。*/
	m_playerIcon[enPlayerSelect_OnePlayer].SetPosition({ -300.0f,0.0f,0.0f });
	/*大きさ設定。*/
	m_playerIcon[enPlayerSelect_OnePlayer].SetScale({ 0.9f,0.9f,1.0f });
	/*描画無効化。*/
	m_playerIcon[enPlayerSelect_OnePlayer].DisableDraw();
	/*更新処理。*/
	m_playerIcon[enPlayerSelect_OnePlayer].Update();
	/*UIマネージャーに追加。*/
	UIManager::GetInstance()->AddUI(&m_playerIcon[enPlayerSelect_OnePlayer]);

	/*初期化。*/
	m_playerIcon[enPlayerSelect_TwoPlayer].Init("Assets/UI/outGame/playerSelect/twoPeople.dds", 1920, 1080);
	/*位置設定。*/
	m_playerIcon[enPlayerSelect_TwoPlayer].SetPosition({ 300.0f,0.0f,0.0f });
	/*大きさ設定。*/
	m_playerIcon[enPlayerSelect_TwoPlayer].SetScale({ 0.9f,0.9f,1.0f });
	/*描画無効化。*/
	m_playerIcon[enPlayerSelect_TwoPlayer].DisableDraw();
	/*更新処理。*/
	m_playerIcon[enPlayerSelect_TwoPlayer].Update();
	/*UIマネージャーに追加。*/
	UIManager::GetInstance()->AddUI(&m_playerIcon[enPlayerSelect_TwoPlayer]);
}

/*ステージアイコンの初期化。*/
void TitleScene::InitStageIcon()
{
	/*初期化。*/
	m_stageIcon[enStageSelect_Stage1].Init("Assets/UI/outGame/stageSelect/iconTrack_1.dds", 1920, 1080);
	/*位置設定。*/
	m_stageIcon[enStageSelect_Stage1].SetPosition({ -300.0f,0.0f,0.0f });
	/*大きさ設定。*/
	m_stageIcon[enStageSelect_Stage1].SetScale({ 1.0f,1.0f,1.0f });
	/*描画無効化。*/
	m_stageIcon[enStageSelect_Stage1].DisableDraw();
	/*更新処理。*/
	m_stageIcon[enStageSelect_Stage1].Update();
	/*UIマネージャーに追加。*/
	UIManager::GetInstance()->AddUI(&m_stageIcon[enStageSelect_Stage1]);

	/*初期化。*/
	m_stageIcon[enStageSelect_Stage2].Init("Assets/UI/outGame/stageSelect/iconTrack_2.dds", 1920, 1080);
	/*位置設定。*/
	m_stageIcon[enStageSelect_Stage2].SetPosition({ 300.0f,0.0f,0.0f });
	/*大きさ設定。*/
	m_stageIcon[enStageSelect_Stage2].SetScale({ 1.0f,1.0f,1.0f });
	/*描画無効化。*/
	m_stageIcon[enStageSelect_Stage2].DisableDraw();
	/*更新処理。*/
	m_stageIcon[enStageSelect_Stage2].Update();
	/*UIマネージャーに追加。*/
	UIManager::GetInstance()->AddUI(&m_stageIcon[enStageSelect_Stage2]);
}

/*選択枠の初期化。*/
void TitleScene::InitFrame()
{
	/*初期化。*/
	m_frame.Init("Assets/UI/outGame/frame.dds", 1920, 1080);
	/*位置設定。*/
	m_frame.SetPosition({ -300.0f,40.0f,0.0f });
	/*大きさ設定。*/
	m_frame.SetScale({ 1.0f,1.0f,1.0f });
	/*描画無効化。*/
	m_frame.DisableDraw();
	/*更新処理。*/
	m_frame.Update();
	/*UIマネージャーに追加。*/
	UIManager::GetInstance()->AddUI(&m_frame);
}

/*Aボタンの初期化。*/
void TitleScene::InitAbutton()
{
	/*初期化。*/
	m_aButton.Init("Assets/UI/outGame/aButton.dds", 1920, 1080);
	/*位置設定。*/
	m_aButton.SetPosition({ 750.0f,-375.0f,0.0f });
	/*大きさ設定。*/
	m_aButton.SetScale({ 0.7f,0.7f,1.0f });
	/*描画無効化。*/
	m_aButton.DisableDraw();
	/*更新処理。*/
	m_aButton.Update();
	/*UIマネージャーに追加。*/
	UIManager::GetInstance()->AddUI(&m_aButton);
}

/*Bボタンの初期化。*/
void TitleScene::InitBButton()
{
	/*初期化。*/
	m_bButton.Init("Assets/UI/outGame/bButton.dds", 1920, 1080);
	/*位置設定。*/
	m_bButton.SetPosition({ -720.0f,-375.0f,0.0f });
	/*大きさ設定。*/
	m_bButton.SetScale({ 0.7f,0.7f,1.0f });
	/*描画無効化。*/
	m_bButton.DisableDraw();
	/*更新処理。*/
	m_bButton.Update();
	/*UIマネージャーに追加。*/
	UIManager::GetInstance()->AddUI(&m_bButton);
}

/*アニメーションの初期化。*/
void TitleScene::InitAnimation()
{
	/*移動アニメーションの初期化。*/
	InitMoveAnimation();

	/*スライドさせるアニメーションの初期化。*/
	InitSlideAnimation();

	/*透明度を変えるアニメーションの初期化。*/
	InitAlpahAnimation();

	/*拡大縮小させるアニメーションの初期化。*/
	InitScaleAnimation();

	/*決定アニメーションの初期化。*/
	InitDecisionAnimation();
}

/*移動アニメーションの初期化。*/
void TitleScene::InitMoveAnimation()
{
	m_moveAnimation = std::make_unique<PositionUIAnimation>();
	m_moveAnimation->SetRender(&m_titleCar).SetPlaySpeed(2.0f).SetRelativePositionY(-300.0f);

	m_moveToScaleUpAnimation = std::make_unique<ScaleUIAnimation>();
	m_moveToScaleUpAnimation->SetRender(&m_titleCar).SetPlaySpeed(2.0f).SetRelativeScale(1.0f);
}

/*スライドさせるアニメーションの初期化。*/
void TitleScene::InitSlideAnimation()
{
	m_slideAnimation = std::make_unique<PositionUIAnimation>();
	m_slideAnimation->SetRender(&m_titleLogo).SetPlaySpeed(2.0f).SetRelativePositionX(200.0f);

	m_slideToAlphaAnimation = std::make_unique<AlphaUIAnimation>();
	m_slideToAlphaAnimation->SetRender(&m_titleLogo).SetPlaySpeed(2.0f).SetRelativeAlpha(1.0f);
}

/*透明度を変えるアニメーションの初期化。*/
void TitleScene::InitAlpahAnimation()
{
	m_alphaAnimation[0] = std::make_unique<AlphaUIAnimation>();
	m_alphaAnimation[0]->SetRender(&m_titleBackGround).SetPlaySpeed(2.0f).SetRelativeAlpha(-1.0f);

	m_alphaAnimation[1] = std::make_unique<AlphaUIAnimation>();
	m_alphaAnimation[1]->SetRender(&m_titleLogo).SetPlaySpeed(2.0f).SetRelativeAlpha(-1.0f);

	m_alphaAnimation[2] = std::make_unique<AlphaUIAnimation>();
	m_alphaAnimation[2]->SetRender(&m_titleCar).SetPlaySpeed(2.0f).SetRelativeAlpha(-1.0f);

	m_alphaAnimation[3] = std::make_unique<AlphaUIAnimation>();
	m_alphaAnimation[3]->SetRender(&m_titleOption[enModeSelect_GameMode]).SetPlaySpeed(2.0f).SetRelativeAlpha(-1.0f);

	m_alphaAnimation[4] = std::make_unique<AlphaUIAnimation>();
	m_alphaAnimation[4]->SetRender(&m_titleOption[enModeSelect_SoundOption]).SetPlaySpeed(2.0f).SetRelativeAlpha(-1.0f);
}

/*拡大縮小させるアニメーションの初期化。*/
void TitleScene::InitScaleAnimation()
{
	m_scaleAnimation = std::make_unique<ScaleUIAnimation>();
	m_scaleAnimation->SetRender(&m_frame).SetPlaySpeed(2.7f).SetLoop(true).SetRelativeScale(-0.05f);
}

/*決定アニメーションの初期化。*/
void TitleScene::InitDecisionAnimation()
{
	m_decisionAnimation = std::make_unique<ScaleUIAnimation>();
}

/*プレイヤー側の操作。*/
void TitleScene::Operation()
{
	/*現在のシーン。*/
	switch (m_currentScene)
	{
	case enScene_Title:/*タイトル。*/
		Title();
		break;
	case enScene_PlayerSelect:/*プレイヤー選択。*/
		PlayerSelect();
		break;
	case enScene_StageSelect:/*ステージ選択。*/
		StageSelect();
		break;
	default:
		break;
	}
}

/*タイトルシーン。*/
void TitleScene::Title()
{
	if (m_soundOption->IsUpdate()) { return; }

	m_titleLogoAnimation.Play();

	/*サウンド設定を開く。*/
	if (g_pad[0]->IsTrigger(enButtonB))
	{
		/*SEを流す。*/
		GameSoundEngine::GetInstance()->PlaySE(SEList_Decision, 4.0f);
		m_soundOption->EnableUpdate();
		m_titleLogoAnimation.Stop();
		return;
	}

	/*Aボタンを押したら選択シーンに切り替える。*/
	if (g_pad[0]->IsTrigger(enButtonA))
	{
		/*タイトルシーンにあるUIを非表示にする。*/
		m_isAlphaAnimation = true;
//		UIManager::GetInstance()->DisableDrawUI(&m_titleBackGround);
//		UIManager::GetInstance()->DisableDrawUI(&m_titleLogo);

		/*選択シーンにあるUIを表示する。*/
		UIManager::GetInstance()->EnableDrawUI(&m_selectBackGround);
		UIManager::GetInstance()->EnableDrawUI(&m_playerIcon[enPlayerSelect_OnePlayer]);
		UIManager::GetInstance()->EnableDrawUI(&m_playerIcon[enPlayerSelect_TwoPlayer]);
		UIManager::GetInstance()->EnableDrawUI(&m_frame);
		UIManager::GetInstance()->EnableDrawUI(&m_aButton);
		UIManager::GetInstance()->EnableDrawUI(&m_bButton);

//		/*シーンの切り替え。*/
//		m_currentScene = enScene_PlayerSelect;

		/*SEを流す。*/
		GameSoundEngine::GetInstance()->PlaySE(SEList_Decision, 4.0f);

		UIManager::GetInstance()->EnableDrawUI(&m_titleLogo);
		m_titleLogoAnimation.DisableDraw();
		m_titleLogoAnimation.Stop();
	}
}

/*プレイヤー選択シーン。*/
void TitleScene::PlayerSelect()
{
	m_scaleAnimation->Update();

	/*左に選択。*/
	if (g_pad[0]->IsTrigger(enButtonLeft))
	{
		/*SEを流す。*/
		GameSoundEngine::GetInstance()->PlaySE(SEList_Select, 4.0f);

		m_scaleAnimation->Reset();
		/*選択肢が左端の場合は右端を選択する。*/
		if (m_currentPlayerSelect == enPlayerSelect_OnePlayer)
		{
			m_currentPlayerSelect = enPlayerSelect_TwoPlayer;
			return;
		}
		m_currentPlayerSelect = static_cast<EnPlayerSelect>(static_cast<int>(m_currentPlayerSelect) - 1);
	}
	/*右に選択。*/
	else if (g_pad[0]->IsTrigger(enButtonRight))
	{
		/*SEを流す。*/
		GameSoundEngine::GetInstance()->PlaySE(SEList_Select, 4.0f);

		m_scaleAnimation->Reset();
		/*選択肢が右端の場合は左端を選択する。*/
		if (m_currentPlayerSelect == enPlayerSelect_TwoPlayer)
		{
			m_currentPlayerSelect = enPlayerSelect_OnePlayer;
			return;
		}
		m_currentPlayerSelect = static_cast<EnPlayerSelect>(static_cast<int>(m_currentPlayerSelect) + 1);
	}

	/*選択を表す枠の位置を変える。*/
	m_frame.SetPosition({ m_playerIcon[m_currentPlayerSelect].GetPosition().x, m_frame.GetPosition().y , m_frame.GetPosition().z });

	for (int i = 0; i < enStageSelect_Num; i++)
	{
		if (m_currentStageSelect == i)
		{
			/*選択している状態。*/
			m_stageIcon[i].SetMulColor(SELECT_ICON_APLHA);
		}
		else
		{
			/*選択していない状態。*/
			m_stageIcon[i].SetMulColor(NOT_SELECT_ICON_APLHA);
		}
	}

	/*Aボタンを押したらインゲームに切り替えるためにロードする。*/
	if (g_pad[0]->IsTrigger(enButtonA))
	{
		/*SEを流す。*/
		GameSoundEngine::GetInstance()->PlaySE(SEList_Decision, 4.0f);

		m_decisionAnimation->SetRender(&m_playerIcon[m_currentStageSelect]).SetPlaySpeed(5.0f).SetRelativeScale(-0.1f);

		/*決定できた。*/
		m_isDecision = true;
		return;
	}

	/*Bボタンを押したらタイトルシーンに戻る。*/
	if (g_pad[0]->IsTrigger(enButtonB))
	{
//		UIManager::GetInstance()->EnableDrawUI(&m_titleBackGround);
//		UIManager::GetInstance()->EnableDrawUI(&m_titleLogo);

		UIManager::GetInstance()->DisableDrawUI(&m_selectBackGround);
		UIManager::GetInstance()->DisableDrawUI(&m_playerIcon[enPlayerSelect_OnePlayer]);
		UIManager::GetInstance()->DisableDrawUI(&m_playerIcon[enPlayerSelect_TwoPlayer]);
		UIManager::GetInstance()->DisableDrawUI(&m_frame);
		UIManager::GetInstance()->DisableDrawUI(&m_aButton);
		UIManager::GetInstance()->DisableDrawUI(&m_bButton);

		for (int i = 0; i < enTitleSceneUI_Num; i++)
		{
			if (i == enTitleSceneUI_Logo)
			{
				m_alphaAnimation[i]->SetBaseAlpha(1.0f).SetTargetAlpha(0.0f);
			}

			m_alphaAnimation[i]->Reset();
		}

		UIManager::GetInstance()->DisableDrawUI(&m_titleLogo);
		m_titleLogoAnimation.EnableDraw();

		m_scaleAnimation->Reset();

		m_currentScene = enScene_Title;

		/*SEを流す。*/
		GameSoundEngine::GetInstance()->PlaySE(SEList_Cancel, 4.0f);
	}
}

/*ステージ選択シーン。*/
void TitleScene::StageSelect()
{
	m_scaleAnimation->Update();

	/*左に選択。*/
	if (g_pad[0]->IsTrigger(enButtonLeft))
	{
		/*SEを流す。*/
		GameSoundEngine::GetInstance()->PlaySE(SEList_Select, 4.0f);

		m_scaleAnimation->Reset();
		/*選択肢が左端の場合は右端を選択する。*/
		if (m_currentStageSelect == enStageSelect_Stage1)
		{
			m_currentStageSelect = enStageSelect_Stage2;
			return;
		}
		m_currentStageSelect = static_cast<EnStageSelect>(static_cast<int>(m_currentStageSelect) - 1);
	}
	/*右に選択。*/
	else if (g_pad[0]->IsTrigger(enButtonRight))
	{
		/*SEを流す。*/
		GameSoundEngine::GetInstance()->PlaySE(SEList_Select, 4.0f);

		m_scaleAnimation->Reset();
		/*選択肢が右端の場合は左端を選択する。*/
		if (m_currentStageSelect == enStageSelect_Stage2)
		{
			m_currentStageSelect = enStageSelect_Stage1;
			return;
		}
		m_currentStageSelect = static_cast<EnStageSelect>(static_cast<int>(m_currentStageSelect) + 1);
	}

	/*選択を表す枠の位置を変える。*/
	m_frame.SetPosition({ m_stageIcon[m_currentStageSelect].GetPosition().x, m_frame.GetPosition().y , m_frame.GetPosition().z });

	for (int i = 0; i < enStageSelect_Num; i++)
	{
		if (m_currentStageSelect == i)
		{
			/*選択している状態。*/
			m_stageIcon[i].SetMulColor(SELECT_ICON_APLHA);
		}
		else
		{
			/*選択していない状態。*/
			m_stageIcon[i].SetMulColor(NOT_SELECT_ICON_APLHA);
		}
	}

	/*Aボタンを押したらインゲームに切り替えるためにロードする。*/
	if (g_pad[0]->IsTrigger(enButtonA))
	{
		/*SEを流す。*/
		GameSoundEngine::GetInstance()->PlaySE(SEList_Decision, 4.0f);

		m_decisionAnimation->SetRender(&m_stageIcon[m_currentStageSelect]).SetPlaySpeed(5.0f).SetRelativeScale(-0.1f);

		/*決定できた。*/
		m_isDecision = true;
		return;
	}

	/*Bボタンを押したらタイトルシーンに戻る。*/
	if (g_pad[0]->IsTrigger(enButtonB))
	{
		UIManager::GetInstance()->EnableDrawUI(&m_playerIcon[enPlayerSelect_OnePlayer]);
		UIManager::GetInstance()->EnableDrawUI(&m_playerIcon[enPlayerSelect_TwoPlayer]);

		UIManager::GetInstance()->DisableDrawUI(&m_stageIcon[enStageSelect_Stage1]);
		UIManager::GetInstance()->DisableDrawUI(&m_stageIcon[enStageSelect_Stage2]);

		m_scaleAnimation->Reset();

		m_currentScene = enScene_PlayerSelect;

		/*SEを流す。*/
		GameSoundEngine::GetInstance()->PlaySE(SEList_Cancel, 4.0f);
	}
}

/*最初の演出の更新処理。*/
void TitleScene::UpdateStartDirection()
{
	if (m_isMoveAnimation)
	{
		UpdateMoveAnimation();
	}
	else if (m_isSlideAnimation)
	{
		UpdateSlideAnimation();
	}
	else
	{
		m_titleLogoAnimation.Play();
		if (g_pad[0]->IsPressAnyKey())
		{
			ChangeMoveAnimationData();
			m_isChangeMoveAnimationData = true;
			m_isMoveAnimation = true;
		}
	}
}

/*移動アニメーションの更新処理。*/
void TitleScene::UpdateMoveAnimation()
{
	m_moveAnimation->Update();
	m_moveToScaleUpAnimation->Update();

	if (m_moveToScaleUpAnimation->IsEnd())
	{
		m_isMoveAnimation = false;

		if (!m_isChangeMoveAnimationData)
		{
			m_isSlideAnimation = true;
		}
		else
		{
			m_isEndStartDirection = true;
			UIManager::GetInstance()->DisableDrawUI(&m_titleCar);
			UIManager::GetInstance()->EnableDrawUI(&m_titleOption[enModeSelect_GameMode]);
			UIManager::GetInstance()->EnableDrawUI(&m_titleOption[enModeSelect_SoundOption]);
		}
	}
}

/*スライドさせるアニメーションの更新処理。*/
void TitleScene::UpdateSlideAnimation()
{
	m_slideAnimation->Update();
	m_slideToAlphaAnimation->Update();

	if (m_slideToAlphaAnimation->IsEnd())
	{
		m_isSlideAnimation = false;
		UIManager::GetInstance()->DisableDrawUI(&m_titleLogo);
		m_titleLogoAnimation.EnableDraw();
	}
}

/*透明度を変えるアニメーションの更新処理。*/
void TitleScene::UpdateAlphaAnimation()
{
	for (int i = 0; i < enTitleSceneUI_Num; i++)
	{
		m_alphaAnimation[i]->Update();
	}

	if (m_alphaAnimation[END_TITLE_SCENE_UI]->IsEnd())
	{
		/*シーンの切り替え。*/
		m_currentScene = enScene_PlayerSelect;

		m_isAlphaAnimation = false;
	}
}

/*決定アニメーションの更新処理。*/
void TitleScene::UpdateDecisionAnimation()
{
	m_decisionAnimation->Update();

	/*アニメーションを最後まで再生したか？*/
	if (m_decisionAnimation->IsEnd())
	{
		/*このアニメーションは逆再生していないか？*/
		if (!m_decisionAnimation->IsReverse())
		{
			/*逆再生する。*/
			m_decisionAnimation->EnableReverse();
		}
		/*このアニメーションは逆再生しているか？*/
		else
		{
			if (m_currentScene == enScene_StageSelect)
			{
				/*フェードアウトに切り替える。*/
				FadeManager::GetInstance()->ChangeFade(FadeManager::enFade_Out);
			}
			else
			{
				m_currentScene = enScene_StageSelect;

				m_decisionAnimation->Reset();

				UIManager::GetInstance()->DisableDrawUI(&m_playerIcon[enPlayerSelect_OnePlayer]);
				UIManager::GetInstance()->DisableDrawUI(&m_playerIcon[enPlayerSelect_TwoPlayer]);

				UIManager::GetInstance()->EnableDrawUI(&m_stageIcon[enStageSelect_Stage1]);
				UIManager::GetInstance()->EnableDrawUI(&m_stageIcon[enStageSelect_Stage2]);

				m_isDecision = false;
			}
		}
	}
}

/*移動アニメーションの情報の切り替え。*/
void TitleScene::ChangeMoveAnimationData()
{
	m_moveAnimation->SetRelativePositionY(-1200.0f);
	m_moveAnimation->Reset();
	m_moveToScaleUpAnimation->SetRelativeScale(1.0f);
	m_moveToScaleUpAnimation->Reset();
}
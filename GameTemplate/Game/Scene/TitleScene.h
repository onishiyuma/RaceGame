#pragma once
#include "Scene/IScene.h"
/**
 * @file TitleScene.h。
 * @brief タイトルシーンクラス。
 * @author Tanimoto。
 * @date 2026/10/13。
 */

class SoundOption;
class TitleScene : public IScene
{
public:
	TitleScene() {};/*コンストラクタ。*/
	~TitleScene();/*デストラクタ。*/

public:
	bool OnLoad() override;
	bool OnInit() override;
	void OnUpdate(float deltaTime) override;
	void OnRender(RenderContext&) override {};
	void OnUnload() override {};

public:/*列挙型。*/

	/*タイトル画面でのシーン。*/
	enum EnScene
	{
		enScene_Title,/*タイトル。*/
		enScene_PlayerSelect,/*プレイヤー選択。*/
		enScene_StageSelect,/*ステージ選択。*/
		enScene_Num/*シーン数。*/
	};

	/*タイトルシーンでのUI。*/
	enum EnTitleSceneUI
	{
		enTitleSceneUI_BackGround,/*背景。*/
		enTitleSceneUI_Logo,/*ロゴ。*/
		enTitleSceneUI_Car,/*カー。*/
		enTitleSceneUI_Play,/*「はじめる」と書かれている選択肢。*/
		enTitleSceneUI_SoundOption,/*「サウンド設定」と書かれている選択肢。*/
		enTitleSceneUI_Num/*UI数。*/
	};

	/*選択する内容。*/
	enum EnModeSelect
	{
		enModeSelect_GameMode,/*ゲームモード。*/
		enModeSelect_SoundOption,/*サウンド設定。*/
		enModeSelect_Num/*選択する数。*/
	};
	enum EnPlayerSelect
	{
		enPlayerSelect_OnePlayer,/*プレイヤー1人。*/
		enPlayerSelect_TwoPlayer,/*プレイヤー2人。*/
		enPlayerSelect_Num/*選択する数。*/
	};
	enum EnStageSelect
	{
		enStageSelect_Stage1,/*ステージ1。*/
		enStageSelect_Stage2,/*ステージ2。*/
		enStageSelect_Num/*選択する数。*/
	};

private:/*メンバ関数。*/
	void InitUI();/*UIの初期化。*/

	void InitTitleBackGround();/*タイトル背景の初期化。*/

	void InitTitleLogo();/*タイトルロゴの初期化。*/

	void InitTitleCar();/*タイトルカーの初期化。*/

	void InitTitleOption();/*タイトル選択の初期化。*/

	void InitSelectBackGround();/*選択背景の初期化。*/

	void InitPlayerIcon();/*プレイヤーアイコンの初期化。*/

	void InitStageIcon();/*ステージアイコンの初期化。*/

	void InitFrame();/*選択枠の初期化。。*/

	void InitAbutton();/*Aボタンの初期化。*/

	void InitBButton();/*Bボタンの初期化。*/

	void InitAnimation();/*アニメーションの初期化。*/

	void InitMoveAnimation();/*移動アニメーションの初期化。*/

	void InitSlideAnimation();/*スライドさせるアニメーションの初期化。*/

	void InitAlpahAnimation();/*透明度を変えるアニメーションの初期化。*/

	void InitScaleAnimation();/*拡大縮小させるアニメーションの初期化。*/

	void InitDecisionAnimation();/*決定アニメーションの初期化。*/

	void Operation();/*プレイヤー側の操作。*/

	void Title();/*タイトルシーン。*/

	void PlayerSelect();/*プレイヤー選択シーン。*/

	void StageSelect();/*ステージ選択シーン。*/

	void UpdateStartDirection();/*最初の演出の更新処理。*/

	void UpdateMoveAnimation();/*移動アニメーションの更新処理。*/

	void UpdateSlideAnimation();/*スライドさせるアニメーションの更新処理。*/

	void UpdateAlphaAnimation();/*透明度を変えるアニメーションの更新処理。*/

	void UpdateDecisionAnimation();/*決定アニメーションの更新処理。*/

	void ChangeMoveAnimationData();/*移動アニメーションの情報の切り替え。*/

public:/*メンバ関数。*/
	
	/**
	 * @brief 現在選択している内容の取得。
	 * @return 現在選択している内容の取得。
	 */
	inline EnPlayerSelect GetPlayerSelect() const
	{
		return m_currentPlayerSelect;
	}

	/**
	 * @brief 現在選択している内容の取得。
	 * @return 現在選択している内容の取得。
	 */
	inline EnStageSelect GetStageSelect() const
	{
		return m_currentStageSelect;
	}

private:/*メンバ変数。*/
	SpriteRender m_titleBackGround;/*タイトル背景。*/
	SpriteRender m_titleLogo;/*タイトルロゴ。*/
	SpriteAnimationRender m_titleLogoAnimation;/*タイトルロゴアニメーション。*/
	SpriteRender m_titleCar;/*タイトルカー。*/
	SpriteRender m_titleOption[enModeSelect_Num];/*タイトル選択。*/
	SpriteRender m_selectBackGround;/*選択背景。*/
	SpriteRender m_playerIcon[enPlayerSelect_Num];/*プレイヤーアイコン。*/
	SpriteRender m_stageIcon[enStageSelect_Num];/*ステージアイコン。*/
	SpriteRender m_frame;/*選択枠。*/
	SpriteRender m_aButton;/*Aボタン。*/
	SpriteRender m_bButton;/*Bボタン。*/
	std::unique_ptr<PositionUIAnimation> m_moveAnimation;/*移動アニメーション。*/
	std::unique_ptr<ScaleUIAnimation> m_moveToScaleUpAnimation;/*移動する際に大きくするアニメーション。*/
	std::unique_ptr<PositionUIAnimation> m_slideAnimation;/*スライドさせるアニメーション。*/
	std::unique_ptr<AlphaUIAnimation> m_slideToAlphaAnimation;/*スライドさせる際に透明度を変えるアニメーション。*/
	std::unique_ptr<AlphaUIAnimation> m_alphaAnimation[enTitleSceneUI_Num];/*透明度を変えるアニメーション。*/
	std::unique_ptr<ScaleUIAnimation> m_scaleAnimation;/*拡大縮小させるアニメーション。*/
	std::unique_ptr<ScaleUIAnimation> m_decisionAnimation;/*決定アニメーション。*/
	bool m_isMoveAnimation = true;/*移動アニメーションが動いているか？*/
	bool m_isSlideAnimation = true;/*スライドさせるアニメーションが動いているか？*/
	bool m_isChangeMoveAnimationData = false;/*移動アニメーションの情報の切り替えしたか？*/
	bool m_isEndStartDirection = false;/*最初の演出が終了したか？*/
	bool m_isAlphaAnimation = false;/*透明度を変えるアニメーションが動いているか？*/
	bool m_isDecision = false;/*決定したか？*/
	EnScene m_currentScene = enScene_Title;/*現在のシーン。*/
	EnPlayerSelect m_currentPlayerSelect = enPlayerSelect_OnePlayer;/*現在の選択。*/
	EnStageSelect m_currentStageSelect = enStageSelect_Stage1;/*現在の選択。*/
	SoundOption* m_soundOption;/*サウンド設定用のポインタ。*/
	DelayTime m_delayTime;/*遅延時間。*/

private:/*スプライトのファイルパス。*/

	std::string m_titleLogoFilePath[9] = {
		"Assets/UI/Title/logoAnim/titleLogo.dds",
		"Assets/UI/Title/logoAnim/titleLogo2.dds",
		"Assets/UI/Title/logoAnim/titleLogo3.dds",
		"Assets/UI/Title/logoAnim/titleLogo4.dds",
		"Assets/UI/Title/logoAnim/titleLogo5.dds",
		"Assets/UI/Title/logoAnim/titleLogo6.dds",
		"Assets/UI/Title/logoAnim/titleLogo7.dds",
		"Assets/UI/Title/logoAnim/titleLogo8.dds",
		"Assets/UI/Title/logoAnim/titleLogo9.dds",
	};
};


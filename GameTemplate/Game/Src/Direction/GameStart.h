#pragma once
/**
 * @file GameStart.h。
 * @brief ゲームスタート演出クラス。
 * @author Tanimoto。
 * @date 2026/11/28。
 */

/*ゲームスタート演出クラス。*/
class GameStart : public IGameObject
{
public:
	GameStart() {};/*コンストラクタ。*/
	~GameStart();/*デストラクタ。*/

public:
	bool Start() override;/*開始処理。*/
	void Update() override;/*更新処理。*/

public:/*列挙型。*/

	/*カウントダウン一覧。*/
	enum EnCountDown
	{
		enCountDown_Three,/*3。*/
		enCountDown_Two,/*2。*/
		enCountDown_One,/*1。*/
		enCountDown_Go,/*GO。*/
		enCountDown_Num/*カウントダウン数。*/
	};

public:/*メンバ関数。*/

	void InitUI();/*UIの初期化。*/

	void InitCountDown(EnCountDown countDown);/*カウントダウンの初期化。*/

	void InitAnimation();/*アニメーションの初期化。*/

	void InitAlphaAnimation();/*透明度を変えるアニメーションの初期化。*/

	void ChangeAlphaAnimationData();/*透明度を変えるアニメーションの情報の切り替え。*/

public:/*メンバ関数。*/

	/**
	 * @brief Goしたか？
	 * @return trueならしている。
	 */
	bool IsGo() const
	{
		m_isGo;
	}

	/**
	 * @brief カウントダウン終了したか？
	 * @return trueなら終了している。
	 */
	bool IsEndCountDown() const
	{
		return m_isEndCountDown;
	}

private:/*メンバ変数。*/
	SpriteRender m_countDown[enCountDown_Num];/*カウントダウン。*/
	std::unique_ptr<AlphaUIAnimation> m_alphaAnimation;/*透明度を変えるアニメーション。*/
	EnCountDown m_currentCountDown = enCountDown_Three;/*現在のカウントダウン。*/
	bool m_isGo = false;/*Goサイン。*/
	bool m_isEndCountDown = false;/*カウントダウン終了したか？*/

private:/*スプライトのファイルパス。*/
	std::string m_countDownFilePath[enCountDown_Num] = {
		"Assets/UI/inGame/gameCount/count_Three.dds",
		"Assets/UI/inGame/gameCount/count_Two.dds",
		"Assets/UI/inGame/gameCount/count_One.dds",
		"Assets/UI/inGame/gameCount/count_Go.dds"
	};/*カウントダウンのファイルパス。*/
};


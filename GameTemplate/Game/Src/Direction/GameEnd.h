#pragma once
/**
 * @file GameEnd.h。
 * @brief ゲーム終了演出クラス。
 * @author Tanimoto。
 * @date 2026/11/30。
 */

/*ゲーム終了演出クラス。*/
class GameEnd : public IGameObject
{
public:
	GameEnd() {};/*コンストラクタ。*/
	~GameEnd();/*デストラクタ。*/

public:
	bool Start() override;/*開始処理。*/
	void Update() override;/*更新処理。*/

public:/*メンバ関数。*/

	void InitUI();/*UIの初期化。*/

	void InitFinish();/*フィニッシュの初期化。*/

	void InitAnimation();/*アニメーションの初期化。*/

	void InitScaleUpAnimation();/*大きくするアニメーションの初期化。*/

	void InitAlphaAnimation();/*透明度を変えるアニメーションの初期化。*/

	void ChangeAlphaAnimationData();/*透明度を変えるアニメーションの情報の切り替え。*/

public:/*メンバ関数。*/

	/**
	 * @brief 演出が終了したか？
	 * @return trueなら終了している。
	 */
	bool IsEndDirection() const
	{
		return m_isEndDirection;
	}

private:/*メンバ変数。*/
	SpriteRender m_finish;/*フィニッシュ。*/
	std::unique_ptr<ScaleUIAnimation> m_scaleUpAnimation;/*大きくするアニメーション。*/
	std::unique_ptr<AlphaUIAnimation> m_alphaAnimation;/*透明度を変えるアニメーション。*/
	bool m_isEndDirection = false;/*演出が終了したか？*/
};


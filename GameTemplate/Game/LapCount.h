#pragma once
/**
 * @file LapCount.h。
 * @brief ラップカウントクラス。
 * @author Tanimoto。
 * @date 2026/11/30。
 */

class LapCount : public IGameObject
{
public:
	LapCount() {};/*コンストラクタ。*/
	~LapCount();/*デストラクタ。*/

public:
	bool Start() override;/*開始処理。*/
	void Update() override;/*更新処理。*/

public:/*列挙型。*/

	/*カウント一覧。*/
	enum EnCount
	{
		enCount_One,/*1。*/
		enCount_Two,/*2．*/
		enCount_Three,/*3。*/
		enCount_Num/*カウント数。*/
	};

private:/*メンバ関数。*/

	void InitUI();/*UIの初期化。*/

	void InitFrame();/*ラップアイコンの初期化。*/

	void InitLapCount(EnCount count);/*ラップカウントの初期化。*/

	void UpdateDisplay();/*表示の更新処理。*/

public:/*メンバ関数。*/

	/**
	 * @brief 2人プレイヤーレイアウトの設定。
	 * @param player レイアウトを設定するプレイヤーの番号(0なら1P、1なら2P)。
	 */
	void SetTwoPlayersLayout(int player)
	{
		m_layoutToPlayer = player;
	}

	/**
	 * @brief ラップの加算。
	 */
	void AddLap()
	{
		if (m_currentLap >= 3) { return; }
		m_currentLap++;
	}

	/**
	 * @brief 現在のラップの取得。
	 * @return 現在のラップ。
	 */
	int GetLap()
	{
		return m_currentLap;
	}

	/**
	 * @brief 通過したチェックポイント数の取得。
	 * @return 通過したチェックポイント数。
	 */
	int GetCheckPoint()
	{
		return m_currentLap - 1;
	}

	/**
	 * @brief UIの描画の有効化。
	 */
	void EnableDrawingUI();

	/**
	 * @brief UIの描画の無効化。
	 */
	void DisableDrawingUI();

private:/*メンバ変数。*/
	SpriteRender m_frame;/*枠。*/
	SpriteRender m_lapCount[enCount_Num];/*カウント。*/
	int m_currentLap = 1;/*現在のラップ。*/
	int m_layoutToPlayer = -1;/*レイアウト(0なら1P、1なら2P)。*/
	bool m_isDrawingUI = true;/*UIを描画するか？*/

private:/*スプライトのファイルパス。*/
	std::string m_lapCountFilePath[enCount_Num] = {
		"Assets/UI/inGame/rapCount/rapCount_One.dds",
		"Assets/UI/inGame/rapCount/rapCount_Two.dds",
		"Assets/UI/inGame/rapCount/rapCount_Three.dds",
	};/*カウントのファイルパス。*/
};


#pragma once
/**
 * @file CoinCount.h。
 * @brief コインカウントクラス。
 * @author Tanimoto。
 * @date 2026/11/30。
 */

class CoinCount : public IGameObject
{
public:
	CoinCount() {};/*コンストラクタ。*/
	~CoinCount();/*デストラクタ。*/

public:
	bool Start() override;/*開始処理。*/
	void Update() override;/*更新処理。*/

public:/*列挙型。*/

	/*〇の位。*/
	enum EnPlace
	{
		enPlace_Ten,/*十の位。*/
		enPlace_One,/*一の位。*/
		enPlace_Num/*位の数*/
	};

	/*カウント一覧。*/
	enum EnCount
	{
		enCount_Zero,/*0。*/
		enCount_One,/*1。*/
		enCount_Two,/*2．*/
		enCount_Three,/*3。*/
		enCount_Four,/*4。*/
		enCount_Five,/*5。*/
		enCount_Six,/*6。*/
		enCount_Seven,/*7。*/
		enCount_Eight,/*8。*/
		enCount_Nine,/*9。*/
		enCount_Num/*カウント数。*/
	};

private:/*メンバ関数。*/

	void InitUI();/*UIの初期化。*/

	void InitFrame();/*枠の初期化。*/

	void InitCount(EnPlace place, EnCount count, int placeIndex);/*カウントの初期化。*/

	void CalcCountDisplayData();/*カウントを表示するためのデータの計算。*/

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
	 * @brief コインの加算。
	 */
	void AddCoin()
	{
		if (m_getCoin >= 10) { return; }
		m_getCoin++;
	}
	void AddCoin(int coin)
	{
		m_getCoin += coin;
	}

	/**
	 * @brief コインの減算。
	 */
	void SubCoin()
	{
		if (m_getCoin <= 0) { return; }
		m_getCoin--;
	}
	void SubCoin(int coin)
	{
		m_getCoin -= coin;
	}

	/**
	 * @brief ゲットしたコインの取得。
	 * @return ゲットしたコイン。
	 */
	int GetCoin()
	{
		return m_getCoin;
	}

	/**
	 * @brief UIの描画の有効化。
	 */
	void EnableDrawingUI();

	/**
	 *@brief UIの描画の無効化。
	 */
	void DisableDrawingUI();

private:/*メンバ変数。*/
	SpriteRender m_frame;/*枠。*/
	SpriteRender m_count[enPlace_Num][enCount_Num];/*カウント。*/
	int m_getCoin = 0;/*ゲットしたコイン。*/
	int m_layoutToPlayer = -1;/*レイアウト(0なら1P、1なら2P)。*/
	std::vector<EnCount> m_countDisplayManager;/*カウントUIを管理する変数。*/
	bool m_isDrawingUI = true;/*UIを描画するか？*/

private:/*スプライトのファイルパス。*/
	std::string m_countFilePath[enCount_Num] = {
		"Assets/UI/inGame/coinCount/coinCount_Zero.dds",
		"Assets/UI/inGame/coinCount/coinCount_One.dds",
		"Assets/UI/inGame/coinCount/coinCount_Two.dds",
		"Assets/UI/inGame/coinCount/coinCount_Three.dds",
		"Assets/UI/inGame/coinCount/coinCount_Four.dds",
		"Assets/UI/inGame/coinCount/coinCount_Five.dds",
		"Assets/UI/inGame/coinCount/coinCount_Six.dds",
		"Assets/UI/inGame/coinCount/coinCount_Seven.dds",
		"Assets/UI/inGame/coinCount/coinCount_Eight.dds",
		"Assets/UI/inGame/coinCount/coinCount_Nine.dds"
	};/*カウントのファイルパス。*/
};


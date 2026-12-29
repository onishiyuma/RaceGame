#pragma once
/**
 * @file Ranking.h。
 * @brief ランキングクラス。
 * @author Tanimoto。
 * @date 2026/11/30。
 */

class Ranking : public IGameObject
{
public:
	Ranking() {};/*コンストラクタ。*/
	~Ranking();/*デストラクタ。*/

public:
	bool Start() override;/*開始処理。*/
	void Update() override;/*更新処理。*/

public:/*構造体。*/

	/*ランクを表示するために必要なデータ。*/
	// Progress is completed laps plus the current-lap fraction, normalized per route.
	struct PlayerData
	{
		int playerType;/*プレイヤーの種類。*/
		float progress;/*レースの進行状況。*/
	};

public:/*列挙型。*/

	/*ランク一覧。*/
	enum EnRank
	{
		enRank_1st,/*1位。*/
		enRank_2nd,/*2位。*/
		enRank_3rd,/*3位。*/
		enRank_4th,/*4位。*/
		enRank_5th,/*5位。*/
		enRank_6th,/*6位。*/
		enRank_7th,/*7位。*/
		enRank_8th,/*8位。*/
		enRank_Num/*ランク数。*/
	};

	/*プレイヤー一覧。*/
	enum EnPlayer
	{
		enPlayer_1P,/*プレイヤー1。*/
		enPlayer_2P,/*プレイヤー2。*/
		enPlayer_CPU1,/*CPU1。*/
		enPlayer_CPU2,/*CPU2。*/
		enPlayer_CPU3,/*CPU3。*/
		enPlayer_CPU4,/*CPU4。*/
		enPlayer_CPU5,/*CPU5。*/
		enPlayer_CPU6,/*CPU6。*/
		enPlayer_Num/*プレイヤー数。。*/
	};

private:/*メンバ関数。*/

	void InitUI();/*UIの初期化。*/

	void InitRank(EnRank rank);/*ランクの初期化。*/

	void UpdateRanking();/*ランキングの更新処理。*/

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
	 * @brief リザルトの表示に必要なプレイヤーのデータの格納。
	 * @param playerType プレイヤーの種類。
	 */
	inline void PushPlayerData(int playerType)
	{
		m_playerDatas.push_back({ playerType, 0.0f });
	}

	/**
	 * @brief レースの進行状況の設定。.
	 * @param playerType プレイヤーの種類。
	 * @param progress レースの進行状況。.
	 */
	// The caller normalizes progress by that player's route length.
	inline void SetProgress(int playerType, float progress)
	{
		auto it = std::find_if(m_playerDatas.begin(), m_playerDatas.end(), [playerType](const PlayerData& playerData) {
			return playerData.playerType == playerType;
		});
		if (it != m_playerDatas.end())
		{
			it->progress = progress;
			UpdateRanking();
			UpdateDisplay();
		}
	}

	/**
	 * @brief ランクを表示するためのターゲットプレイヤーの設定。
	 * @param playerType プレイヤーの種類。
	 */
	inline void SetTargetPlayer(int playerType)
	{
		m_targetPlayer = static_cast<EnPlayer>(playerType);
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
	std::vector<PlayerData> m_playerDatas;/*リザルトの表示に必要なプレイヤーのデータ。*/
	SpriteRender m_rank[enRank_Num];/*ランク。*/
	EnPlayer m_targetPlayer = enPlayer_Num;/*ランクを表示するためのターゲットプレイヤー。*/
	EnRank m_currentRanking = enRank_Num;/*現在の順位。*/
	bool m_isDrawingUI = true;/*UIを描画するか？*/
	int m_layoutToPlayer = -1;/*レイアウト(0なら1P、1なら2P)。*/

private:/*スプライトのファイルパス。*/
	std::string m_rankingFilePath[enRank_Num] = {
		"Assets/UI/inGame/ranking/rankingOne.dds",
		"Assets/UI/inGame/ranking/rankingTwo.dds",
		"Assets/UI/inGame/ranking/rankingThree.dds",
		"Assets/UI/inGame/ranking/rankingFour.dds",
		"Assets/UI/inGame/ranking/rankingFive.dds",
		"Assets/UI/inGame/ranking/rankingSix.dds",
		"Assets/UI/inGame/ranking/rankingSeven.dds",
		"Assets/UI/inGame/ranking/rankingEight.dds"
	};/*ランキングのファイルパス。*/
};


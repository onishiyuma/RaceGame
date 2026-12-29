#pragma once
#include <random>

/**
 * @file ItemBoxUI.h。
 * @brief アイテムボックスUIクラス。
 * @author Tanimoto。
 * @date 2026/11/26。
 */

/*アイテムボックスUIクラス。*/
class ItemBoxUI : public IGameObject
{
public:
	ItemBoxUI() {};/*コンストラクタ。*/
	~ItemBoxUI();/*デストラクタ。*/

public:
	bool Start() override;/*開始処理。*/
	void Update() override;/*更新処理。*/

public:/*列挙型。*/

	/*アイテム一覧*/
	enum EnItem
	{
		enItem_Mashroom,/*キノコ。*/
		enItem_Coin,/*コイン。*/
		enItem_Banana,/*バナナ。*/
		enItem_Shell,/*こうら。*/
		enItem_Bomb,/*ボム。*/
		enItem_Star,/*スター。*/
		enItem_Num/*アイテム数。*/
	};

private:/*メンバ関数。*/

	void InitUI();/*UIの初期化。*/

	void InitFrame();/*枠の初期化。*/
		
	void InitItemIcon(EnItem item);/*アイテムアイコンの初期化。*/

	void InitAnimation();/*アニメーションの初期化。*/

	void InitDownSlideAnimation();/*下にスライドさせるアニメーション。*/

	void UpdateRoulette();/*ルーレットの更新処理。*/

	void UpdateDisplay();/*表示の更新処理。*/

	void ChangeFirstSlideAnimationData();/*下にスライドさせるアニメーションの情報の切り替え。*/

	void ChangeSecondSlideAnimationData();/*下にスライドさせるアニメーションの情報の切り替え。*/

	void ChangeThirdSlideAnimationData();/*下にスライドさせるアニメーションの情報の切り替え。*/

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
	 * @brief アイテムの取得。
	 * @return ルーレットで止まった時のアイテム。
	 */
	EnItem GetItem() const
	{
		return m_stopItem;
	}

	/**
	 * @brief ルーレット終了したか？
	 * @return trueなら終了している。
	 */
	bool IsEndRoulette() const
	{
		return m_isEndRoulette;
	}

	/**
	 * @brief UIの描画の有効化。
	 */
	void EnableDrawingUI();

	/**
	 * @brief UIの描画の無効化。
	 */
	void DisableDrawingUI();

	/**
	 * @brief リセット処理。
	 */
	void Reset();

private:/*メンバ変数。*/
	SpriteRender m_frame;/*枠。*/
	SpriteRender m_itemIcon[enItem_Num];/*アイテムアイコン。*/
	SpriteRender m_dualItemIcon[enItem_Num];/*アイテムアイコン(二重用)。*/
	std::unique_ptr<PositionUIAnimation> m_downSlideAnimiation[3];/*下にスライドさせるアニメーション。*/
	EnItem m_currentItem = enItem_Mashroom;/*現在示しているアイテム。*/
	EnItem m_nextItem = enItem_Coin;/*次に示しているアイテム。*/
	EnItem m_stopItem = enItem_Num;/*ルーレットで止まった時のアイテム。*/
	bool m_isDecisionItem = false;/*アイテムが決定したか？*/
	bool m_isStopRoulette = false;/*ルーレットを止めるか？*/
	bool m_isEndRoulette = false;/*ルーレット終了したか？*/
	bool m_isDrawingUI = true;/*UIを描画するか？*/
	int m_layoutToPlayer = -1;/*レイアウト(0なら1P、1なら2P)。*/
	DelayTime m_delayTime;/*遅延時間。*/
	std::mt19937 m_randomEngine{ std::random_device{}() };/*乱数エンジン*/

private:/*スプライトのファイルパス。*/
	std::string m_itemIconFilePath[enItem_Num] = {
		"Assets/UI/inGame/item/mashroom.dds",
		"Assets/UI/inGame/item/coin.dds",
		"Assets/UI/inGame/item/banana.dds",
		"Assets/UI/inGame/item/shell.dds",
		"Assets/UI/inGame/item/bomb.dds",
		"Assets/Ui/inGame/item/star.dds"
	};/*アイテムアイコンのファイルパス。*/
};


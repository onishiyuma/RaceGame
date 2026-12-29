#pragma once
#include "Src/Item/ItemBoxUI.h"
#include "CoinCount.h"
#include "LapCount.h"
#include "Ranking.h"
/**
 * @file InGameHUD.h。
 * @brief インゲーム用のHUDクラス。
 * @author Tanimoto。
 * @date 2026/12/3。
 */

/*インゲーム用のHUDクラス。*/
class InGameHUD : public IGameObject
{
public:
	InGameHUD() {};/*コンストラクタ。*/
	~InGameHUD();/*デストラクタ。*/

public:
	bool Start() override;/*開始処理。*/
	void Update() override;/*更新処理。*/

public:/*列挙型。*/

	/*表示するHUD一覧。*/
	enum EnDisplayHUD
	{
		enDisplayHUD_1P,/*1P。*/
		enDisplayHUD_2P,/*2P。*/
		enDisplayHUD_Num/*表示数。*/
	};

public:/*メンバ関数。*/

	void AddCoin(EnDisplayHUD displayHUD)
	{
		if (m_coinCount[displayHUD] != nullptr) m_coinCount[displayHUD]->AddCoin();
	}

	void SubCoin(EnDisplayHUD displayHUD)
	{
		if (m_coinCount[displayHUD] != nullptr) m_coinCount[displayHUD]->SubCoin();
	}

	void AddLap(EnDisplayHUD displayHUD)
	{
		if (m_lapCount[displayHUD] != nullptr) m_lapCount[displayHUD]->AddLap();
	}

	void ResetItemBox(EnDisplayHUD displayHUD)
	{
		if (m_itemBox[displayHUD] != nullptr) m_itemBox[displayHUD]->Reset();
	}

public:/*メンバ関数。*/

	/*HUDのアクティブ化。*/
	void ActiveHUD();
	/*HUDの非アクティブ化。*/
	void DeactiveHUD();

	/*アイテムボックスのアクティブ化。*/
	void ActiveItemBox(EnDisplayHUD displayHUD)
	{
		if (m_itemBox[displayHUD] != nullptr){
			m_itemBox[displayHUD]->Activate();
			m_itemBox[displayHUD]->DisableDrawingUI();
		}
	}
	/*アイテムボックスの非アクティブ化。*/
	void DeactiveItemBox(EnDisplayHUD displayHUD)
	{
		if (m_itemBox[displayHUD] != nullptr) {
			m_itemBox[displayHUD]->Deactivate();
			m_itemBox[displayHUD]->DisableDrawingUI();
		}
	}

private:/*メンバ変数。*/
	ItemBoxUI* m_itemBox[enDisplayHUD_Num] = { nullptr };/*アイテムボックス。*/
	CoinCount* m_coinCount[enDisplayHUD_Num] = { nullptr };/*コインカウント。*/
	LapCount* m_lapCount[enDisplayHUD_Num] = { nullptr };/*ラップカウント。*/
	Ranking* m_ranking[enDisplayHUD_Num] = { nullptr };/*ランキング。*/
	SpriteRender m_line;/*2人プレイ用の境界線。*/
	bool m_isTwoPlayersLayout = false;/*2人プレイ用のレイアウトにするか？*/
};


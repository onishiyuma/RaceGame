#include "stdafx.h"
#include "ItemBoxUI.h"

namespace
{
	const float ITEM_SLOT_INNER_RADIUS = 395.0f;

	const int FIRST_ITEM = 0;

	const int SECOND_ITEM = 1;

	const int END_ITEM = ItemBoxUI::enItem_Num - 1;
}

ItemBoxUI::~ItemBoxUI()
{
	UIManager::GetInstance()->DeleteUI(&m_frame);

	for (int i = 0; i < enItem_Num; i++)
	{
		UIManager::GetInstance()->DeleteUI(&m_itemIcon[i]);
	}
}

/*開始処理。*/
bool ItemBoxUI::Start()
{
	/*UIの初期化。*/
	InitUI();

	/*アニメーションの初期化。*/
	InitAnimation();

	return true;
}

/*更新処理。*/
void ItemBoxUI::Update()
{
	/*ルーレットの更新処理。*/
	UpdateRoulette();
}

/*UIの初期化。*/
void ItemBoxUI::InitUI()
{
	/*枠の初期化。*/
	InitFrame();

	for (int i = 0; i < enItem_Num; i++)
	{
		/*アイテムアイコンの初期化。*/
		InitItemIcon((EnItem)i);
	}
}

/*枠の初期化。*/
void ItemBoxUI::InitFrame()
{
	m_frame.Init("Assets/UI/inGame/item/itemSlot.dds", 1920, 1080);
	if (m_layoutToPlayer != ONE_PLAYER)
	{
		if (m_layoutToPlayer == TWO_PLAYERS_LAYER_1P)
		{
			m_frame.SetPosition({ -645.0f,300.0f,0.0f });
			m_frame.SetScale({ 0.16f,0.16f,1.0f });
		}
		else if(m_layoutToPlayer == TWO_PLAYERS_LAYER_2P)
		{
			m_frame.SetPosition({ 645.0f,300.0f,0.0f });
			m_frame.SetScale({ 0.16f,0.16f,1.0f });
		}
	}
	else
	{
		m_frame.SetPosition({ -605.0f,300.0f,0.0f });
		m_frame.SetScale({ 0.18f,0.18f,1.0f });
	}
	m_frame.Update();

	/*UIマネージャーに追加。*/
	UIManager::GetInstance()->AddUI(&m_frame);
}

/*アイテムアイコンの初期化。*/
void ItemBoxUI::InitItemIcon(EnItem item)
{
	const Vector3& framePosition = m_frame.GetPosition();
	const Vector3& frameScale = m_frame.GetScale();
	const Vector4 clipCircle(
		FRAME_BUFFER_W * 0.5f + framePosition.x,
		FRAME_BUFFER_H * 0.5f - framePosition.y,
		ITEM_SLOT_INNER_RADIUS * frameScale.x,
		0.0f
	);

	m_itemIcon[item].InitClipCircle(m_itemIconFilePath[item].c_str(), 1920, 1080, clipCircle);
	if (m_layoutToPlayer != ONE_PLAYER)
	{
		if (m_layoutToPlayer == TWO_PLAYERS_LAYER_1P)
		{
			m_itemIcon[item].SetPosition({ -645.0f,525.0f,0.0f });
			m_itemIcon[item].SetScale({ 0.16f,0.16f,1.0f });
		}
		else if (m_layoutToPlayer == TWO_PLAYERS_LAYER_2P)
		{
			m_itemIcon[item].SetPosition({ 645.0f,525.0f,0.0f });
			m_itemIcon[item].SetScale({ 0.16f,0.16f,1.0f });
		}
	}
	else
	{
		m_itemIcon[item].SetPosition({ -605.0f,525.0f,0.0f });
		m_itemIcon[item].SetScale({ 0.18f,0.18f,1.0f });
	}
	m_itemIcon[item].Update();

	m_dualItemIcon[item].InitClipCircle(m_itemIconFilePath[item].c_str(), 1920, 1080, clipCircle);
	if (m_layoutToPlayer != ONE_PLAYER)
	{
		if (m_layoutToPlayer == TWO_PLAYERS_LAYER_1P)
		{
			m_dualItemIcon[item].SetPosition({ -645.0f,525.0f,0.0f });
			m_dualItemIcon[item].SetScale({ 0.16f,0.16f,1.0f });
		}
		else if (m_layoutToPlayer == TWO_PLAYERS_LAYER_2P)
		{
			m_dualItemIcon[item].SetPosition({ 645.0f,525.0f,0.0f });
			m_dualItemIcon[item].SetScale({ 0.16f,0.16f,1.0f });
		}
	}
	else
	{
		m_dualItemIcon[item].SetPosition({ -605.0f,525.0f,0.0f });
		m_dualItemIcon[item].SetScale({ 0.18f,0.18f,1.0f });
	}
	m_dualItemIcon[item].Update();

	/*UIマネージャーに追加。*/
	UIManager::GetInstance()->AddUI(&m_itemIcon[item]);
	UIManager::GetInstance()->AddUI(&m_dualItemIcon[item]);
}

/*アニメーションの初期化。*/
void ItemBoxUI::InitAnimation()
{
	/*下にスライドさせるアニメーションの初期化。*/
	InitDownSlideAnimation();
}

/*下にスライドさせるアニメーションの初期化。*/
void ItemBoxUI::InitDownSlideAnimation()
{
	m_downSlideAnimiation[0] = std::make_unique<PositionUIAnimation>();
	m_downSlideAnimiation[0]->SetRender(&m_itemIcon[FIRST_ITEM]).SetPlaySpeed(2.0f).SetRelativePositionY(-550.0f);

	m_downSlideAnimiation[1] = std::make_unique<PositionUIAnimation>();
	m_downSlideAnimiation[1]->SetRender(&m_itemIcon[SECOND_ITEM]).SetPlaySpeed(2.0f).SetStartDelayTime(0.25f).SetRelativePositionY(-550.0f);

	m_downSlideAnimiation[2] = std::make_unique<PositionUIAnimation>();
	m_downSlideAnimiation[2]->SetRender(&m_itemIcon[FIRST_ITEM]).SetPlaySpeed(6.0f).SetRelativePositionY(-225.0f);
}

/*下にスライドさせるアニメーションの情報の切り替え。*/
void ItemBoxUI::ChangeFirstSlideAnimationData()
{
	m_currentItem = static_cast<EnItem>(static_cast<int>(m_currentItem) + 2);

	if (m_currentItem >= END_ITEM)
	{
		m_currentItem = (EnItem)FIRST_ITEM;
	}

	m_downSlideAnimiation[0]->SetRender(&m_itemIcon[m_currentItem]);
}

/*下にスライドさせるアニメーションの情報の切り替え。*/
void ItemBoxUI::ChangeSecondSlideAnimationData()
{
	m_nextItem = static_cast<EnItem>(static_cast<int>(m_nextItem) + 2);

	if (m_nextItem >= END_ITEM + 1)
	{
		m_nextItem = (EnItem)SECOND_ITEM;
	}

	m_downSlideAnimiation[1]->SetRender(&m_itemIcon[m_nextItem]);
}

/*下にスライドさせるアニメーションの情報の切り替え。*/
void ItemBoxUI::ChangeThirdSlideAnimationData()
{
	std::uniform_int_distribution<int> itemDistribution(0, enItem_Num - 1);
	m_stopItem = static_cast<EnItem>(itemDistribution(m_randomEngine));

	if (m_stopItem != m_currentItem && m_stopItem != m_nextItem)
	{
		m_downSlideAnimiation[2]->SetRender(&m_itemIcon[m_stopItem]);
	}
	else
	{
		m_downSlideAnimiation[2]->SetRender(&m_dualItemIcon[m_stopItem]);
	}
}

/*ルーレットの更新処理。*/
void ItemBoxUI::UpdateRoulette()
{
	if (m_isDrawingUI)
	{
		/*表示の更新処理。*/
		UpdateDisplay();
	}
	
	m_downSlideAnimiation[0]->Update();
	m_downSlideAnimiation[1]->Update();
	if (m_isStopRoulette)
	{
		m_downSlideAnimiation[2]->Update();
	}

	if (!m_isDecisionItem)
	{
		if (m_delayTime.Execute(2.0f))
		{
			ChangeThirdSlideAnimationData();
			m_isDecisionItem = true;
		}
	}

	if (m_downSlideAnimiation[0]->IsEnd())
	{
		if (!m_isDecisionItem)
		{
			m_downSlideAnimiation[0]->Reset();
			ChangeFirstSlideAnimationData();
		}
		else
		{
			m_isStopRoulette = true;
		}
	}

	if (m_downSlideAnimiation[1]->IsEnd())
	{
		if (!m_isDecisionItem)
		{
			m_downSlideAnimiation[1]->Reset();
			ChangeSecondSlideAnimationData();
		}
		else
		{
			m_isStopRoulette = true;
		}
	}
}

/*表示の更新処理。*/
void ItemBoxUI::UpdateDisplay()
{
	for (int i = 0; i < enItem_Num; i++)
	{
		if (m_currentItem == i || m_nextItem == i || m_stopItem == i)
		{
			m_itemIcon[i].EnableDraw();
		}
		else
		{
			m_itemIcon[i].DisableDraw();
		}

		if (m_stopItem == i && (m_stopItem == m_currentItem || m_stopItem == m_nextItem))
		{
			m_dualItemIcon[i].EnableDraw();
		}
		else
		{
			m_dualItemIcon[i].DisableDraw();
		}
	}
}

/*UIの描画の有効化。*/
void ItemBoxUI::EnableDrawingUI()
{
	UIManager::GetInstance()->EnableDrawUI(&m_frame);
	for (int i = 0; i < enItem_Num; i++)
	{
		UIManager::GetInstance()->EnableDrawUI(&m_itemIcon[i]);
		UIManager::GetInstance()->EnableDrawUI(&m_dualItemIcon[i]);
	}
	m_isDrawingUI = true;
}

/*UIの描画の無効化。*/
void ItemBoxUI::DisableDrawingUI()
{
	UIManager::GetInstance()->DisableDrawUI(&m_frame);
	for(int i = 0; i < enItem_Num; i++)
	{
		UIManager::GetInstance()->DisableDrawUI(&m_itemIcon[i]);
		UIManager::GetInstance()->DisableDrawUI(&m_dualItemIcon[i]);
	}
	m_isDrawingUI = false;
}

/*リセット処理。*/
void ItemBoxUI::Reset()
{
	Activate();
	EnableDrawingUI();
	if (m_stopItem < enItem_Num)
	{
		const int stoppedItem = static_cast<int>(m_stopItem);
		m_currentItem = static_cast<EnItem>(stoppedItem - stoppedItem % 2);
		m_nextItem = static_cast<EnItem>(static_cast<int>(m_currentItem) + 1);
	}

	m_stopItem = enItem_Num;
	m_isDecisionItem = false;
	m_isStopRoulette = false;
	m_isEndRoulette = false;

	m_downSlideAnimiation[2]->Reset();
	m_downSlideAnimiation[0]->SetRender(&m_itemIcon[m_currentItem]);
	m_downSlideAnimiation[0]->Reset();
	m_downSlideAnimiation[1]->SetRender(&m_itemIcon[m_nextItem])
		.SetStartDelayTime(0.25f)
		.Reset();
}
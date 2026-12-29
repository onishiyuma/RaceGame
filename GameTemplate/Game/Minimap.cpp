#include "stdafx.h"
#include "Minimap.h"

Minimap::~Minimap()
{
	UIManager::GetInstance()->DeleteUI(&m_road);
	UIManager::GetInstance()->DeleteUI(&m_player1);
	//UIManager::GetInstance()->DeleteUI(&m_player1);
	for (int i = 0; i < CPU_MAX; i++)
	{
		UIManager::GetInstance()->DeleteUI(&m_cpuIcons[i]);
	}
}

//==============================================================================
// 開始処理。画像の読み込みと、表示の準備をする。(最初に1回だけ呼ばれる)
//==============================================================================
bool Minimap::Start()
{
	if (m_currentRoad == enRoad_Num) { return true; }

	////プレイヤーを探す。(位置を毎フレーム聞きに行くため、ここで覚えておく)
	//m_player = FindGO<Player>("player");

	////---------- ミニマップ本体(コースの絵)の準備 ----------
	//m_road.Init(m_roadFilePath[m_currentRoad].c_str(), IMG_W, IMG_H);
	//m_road.SetPosition(Vector3(m_mapCenter.x, m_mapCenter.y, 0.0f));

	////拡大率をマイナスにすると、画像が反転して表示される。
	////(反転する設定のときは、拡大率の符号を逆にしている)
	//const float sx = m_flipX ? -m_displayScale : m_displayScale;
	//const float sy = m_flipY ? -m_displayScale : m_displayScale;
	//m_road.SetScale(Vector3(sx, sy, 1.0f));

	////ミニマップは動かないので、設定を反映するための更新は、ここで1回だけ行う。
	//m_road.Update();
	//UIManager::GetInstance()->AddUI(&m_road);

	////---------- 1Pの点の準備 ----------
	//m_player1.Init("Assets/UI/inGame/miniMap/minimap_1P.DDS", ICON_W, ICON_H);
	//m_player1.SetScale(Vector3(m_iconScale, m_iconScale, 1.0f));

	//UIManager::GetInstance()->AddUI(&m_player1);

	////2Pの点(使うときにコメントを外す)。
	////m_player2.Init("Assets/UI/miniMap/minimap_2P.DDS", ICON_W, ICON_H);
	////m_player2.SetScale(Vector3(m_iconScale, m_iconScale, 1.0f));

	////---------- CPUの点の準備(台数分) ----------
	//for (int i = 0; i < CPU_MAX; i++) {
	//	m_cpuIcons[i].Init("Assets/UI/inGame/miniMap/minimap_CPU.DDS", ICON_W, ICON_H);
	//	m_cpuIcons[i].SetScale(Vector3(m_iconScale, m_iconScale, 1.0f));
	//	UIManager::GetInstance()->AddUI(&m_cpuIcons[i]);
	//}

	//////【デバッグ用】座標表示の設定。
	////m_posFont.SetPosition(Vector3(-900.0f, 400.0f, 0.0f));
	////m_posFont.SetScale(1.0f);
	////m_posFont.SetColor(Vector4(1.0f, 1.0f, 0.0f, 1.0f));	//黄色。

	return true;
}

//==============================================================================
// 変換1段階目:3Dの座標 → ミニマップ画像上のピクセル座標
//
//   画像上の位置 = スタート地点の画像上の位置 + 3Dでの移動距離 × 倍率
//
// 高さ(y)は使わない。ミニマップは真上から見た図なので、xとzだけで決まる。
//==============================================================================
Vector2 Minimap::WorldToImagePx(const Vector3& worldPos) const
{
	return Vector2(
		m_originPx.x + worldPos.x * m_mapScale,		//画像の横方向(u)
		m_originPx.y + worldPos.z * m_mapScale);	//画像の縦方向(v)
}

//==============================================================================
// 変換2段階目:画像上のピクセル座標 → 画面上の表示位置
//
//   1. 画像の中心からのずれを求める
//   2. ミニマップの拡大率をかける
//   3. 反転する設定なら、ずれの向きを逆にする
//   4. ミニマップの表示位置(中心)に足して、画面上の位置にする
//==============================================================================
Vector3 Minimap::ImagePxToUI(const Vector2& px) const
{
	//画像の中心(IMG_W/2, IMG_H/2)からのずれを、表示する大きさに合わせて縮める。
	float dx = (px.x - IMG_W * 0.5f) * m_displayScale;
	float dy = (px.y - IMG_H * 0.5f) * m_displayScale;

	//ミニマップを反転して表示しているので、点のずれの向きも同じように逆にする。
	if (m_flipX) { dx = -dx; }	//左右反転。
	if (m_flipY) { dy = -dy; }	//上下反転。

	return Vector3(
		m_mapCenter.x + dx,
		m_mapCenter.y - dy,		//画像は下に行くほどYが増えるが、画面は上に行くほどYが増えるため、符号を逆にする。
		0.0f);
}

//==============================================================================
// 更新処理。プレイヤーとCPUの点を、現在位置に動かす。(毎フレーム呼ばれる)
//
// 各キャラクターの位置を聞きに行き、2段階の変換をして、点の位置にセットする。
// プレイヤーもCPUも同じ変換を使っている。
//==============================================================================
void Minimap::Update()
{
	if (m_currentRoad == enRoad_Num) { return; }

	////---------- CPUの点を動かす(台数分) ----------
	//for (int i = 0; i < CPU_MAX; i++) {
	//	//登録されていないCPUは、飛ばす。
	//	if (m_cpus[i] == nullptr) {
	//		continue;
	//	}
	//	//CPUの現在位置を、3D座標 → 画像上のピクセル → 画面上の位置、の順に変換する。
	//	Vector2 cpuPx = WorldToImagePx(m_cpus[i]->GetPosition());
	//	m_cpuIcons[i].SetPosition(ImagePxToUI(cpuPx));
	//	//SetPositionだけでは画面に反映されないので、Update()も呼ぶ。
	//	m_cpuIcons[i].Update();
	//}

	////---------- プレイヤーの点を動かす ----------
	////プレイヤーが見つかっているときだけ行う。
	//if (m_player != nullptr) {
	//	////【デバッグ用】今の座標を画面に表示する。
	//	//wchar_t text[128];
	//	//swprintf_s(text, L"x = %.1f\nz = %.1f", m_player->position.x, m_player->position.z);
	//	//m_posFont.SetText(text);

	//	Vector2 px = WorldToImagePx(m_player->position);
	//	m_player1.SetPosition(ImagePxToUI(px));
	//	m_player1.Update();
	//}
}
#pragma once

//class Player;
//class CPU;

//==============================================================================
// ミニマップクラス
//
// 【やっていること】
//   コース全体の絵(ミニマップ画像)を画面の隅に表示し、その上に
//   プレイヤーとCPUの現在位置を「点」で重ねて表示する。
//
// 【使い方】
//   Game側で NewGO<minimap> したあと、SetCPU() でCPUを登録する。
//   プレイヤーは Start() 内で FindGO("player") で自動的に探す。
//
// 【位置の求め方】
//   3Dの座標(x, z) → ミニマップ画像上のピクセル → 画面上の位置
//   の2段階で変換する。(変換の詳細は minimap.cpp を参照)
//==============================================================================
class Minimap : public IGameObject
{
public:
	Minimap() {};
	~Minimap();

	//開始処理。画像の読み込みや、プレイヤーの検索を行う。(最初に1回だけ呼ばれる)
	bool Start();
	//更新処理。プレイヤーとCPUの点を、現在位置に動かす。(毎フレーム呼ばれる)
	void Update();

	/*ステージ。*/
	enum EnRoad {
		enRoad_Track1,
		enRoad_Track2,
		enRoad_Num
	};

	///// <summary>
	///// ミニマップに表示するCPUを登録する。
	///// 登録したCPUの位置を、毎フレーム点として表示する。
	///// </summary>
	///// <param name="index">何番目のCPUか(0〜5)。範囲外の番号は無視する。</param>
	///// <param name="cpu">CPU。</param>
	//void SetCPU(const int index, CPU* cpu)
	//{
	//	if (index >= 0 && index < CPU_MAX) {
	//		m_cpus[index] = cpu;
	//	}
	//}

	/**
	 * @brief ミニマップを表示するコースの設定。
	 * @param road ステージ。
	 */
	void SetRoad(EnRoad road)
	{
		/*一度の変更のみ。*/
		if (enRoad_Num) { m_currentRoad = road; }
	}

private:
	/// <summary>
	/// 3Dの座標を、ミニマップ画像上のピクセル座標に変換する。(変換1段階目)
	/// 高さ(y)は使わない。真上から見た図なので、xとzだけで位置が決まる。
	/// </summary>
	/// <param name="worldPos">3D空間での座標。</param>
	/// <returns>ミニマップ画像上のピクセル座標。(画像の左上が原点)</returns>
	Vector2 WorldToImagePx(const Vector3& worldPos) const;

	/// <summary>
	/// 画像上のピクセル座標を、画面上の表示位置に変換する。(変換2段階目)
	/// ミニマップの拡大率、表示位置、反転設定を反映する。
	/// </summary>
	/// <param name="px">ミニマップ画像上のピクセル座標。</param>
	/// <returns>画面上の座標。(画面の中心が原点)</returns>
	Vector3 ImagePxToUI(const Vector2& px) const;

private:
	//CPUの最大数。(ミニマップに表示できるCPUの台数)
	static constexpr int CPU_MAX = 6;

	//---------- 表示する画像 ----------
	SpriteRender m_road;					//ミニマップ本体(コース全体の絵)。
	SpriteRender m_player1;					//1Pの点。
	SpriteRender m_player2;					//2Pの点。(まだ使っていない)
	SpriteRender m_cpuIcons[CPU_MAX];		//CPUの点。(台数分)
	//FontRender m_posFont;					//【デバッグ用】座標表示。測定が終わったら消す。

	//---------- 位置を取得する相手 ----------
//	Player* m_player = nullptr;				//プレイヤー。(位置を聞きに行く相手)
//	CPU* m_cpus[CPU_MAX] = {};				//CPU。(台数分。SetCPU()で登録される)

	//---------- 画像のサイズ(ピクセル) ----------
	//ミニマップ画像のサイズ。
	static constexpr float IMG_W = 1920.0f;
	static constexpr float IMG_H = 1080.0f;

	//点の画像のサイズ。(ミニマップ画像と同じ大きさで、中心に点が描かれている)
	static constexpr float ICON_W = 1920.0f;
	static constexpr float ICON_H = 1080.0f;

	//---------- 表示の設定 ----------
	Vector2 m_mapCenter = Vector2(600.0f, -50.0f);	//画面上のミニマップの中心位置。(画面の中心が原点、右下あたり)
	float m_displayScale = 0.3f;					//ミニマップの拡大率。(0.3 = 元の画像の30%の大きさで表示)
	float m_iconScale = 1.0f;						//点の拡大率。(大きくしたいときは数字を上げる)

	//---------- 反転の設定 ----------
	//3Dのコースモデルが、ミニマップ画像と左右反対向きに作られているため、
	//ミニマップ側を反転して見た目を合わせている。
	//反転が必要ない場合は、両方 false にする。
	bool m_flipX = true;	//左右反転するか。
	bool m_flipY = false;	//上下反転するか。

	//---------- 3D座標 → 画像ピクセルの変換に使う数字 ----------
	//コースを実際に歩いて測った座標と、ミニマップ画像を見比べて決めた値。
	//ずれたときは、この2つを調整する。
	float m_mapScale = 0.089f;						//3D空間の距離1が、画像上で何ピクセルにあたるか。
	Vector2 m_originPx = Vector2(862.0f, 779.0f);	//スタート地点(3D座標の0,0)が、画像上のどこにあたるか。

	EnRoad m_currentRoad = enRoad_Num;

private:
	std::string m_roadFilePath[enRoad_Num] = {
		"Assets/UI/inGame/miniMap/minimap_Track1.DDS",
		"Assets/UI/inGame/miniMap/minimap_Track1.DDS"/*TODO: Track2用のUIが完成したら変更。*/
	};
};
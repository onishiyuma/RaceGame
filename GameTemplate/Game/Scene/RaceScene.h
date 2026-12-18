#pragma once
#include "Scene/IScene.h"
#include "AssetDatabase.h"
#include "Stage/StageLoader/StageDefinition.h"
#include "Stage/Stage.h"
#include "Src/Car/CarDatabase.h"
#include "Src/Race/RaceEntryDefinition.h"
#include "Src/Car/Car.h"
#include "Src/Car/CarManager.h"
#include "Stage/StageObject.h"
#include "Src/Car/CarController/PlayerController.h"
#include "TreasureBoxManager.h"
#include "CoinManager.h"

/// <summary>
/// レースを行うシーン。
/// </summary>


class RaceScene : public IScene
{
public:
	RaceScene() = default;
	~RaceScene() override = default;

protected:
	/// <summary>
	/// ステージ情報と必要なリソースをロードする。
	/// </summary>
	bool OnLoad() override;

	/// <summary>
	/// ロードした情報からステージを構築する。
	/// </summary>
	bool OnInit() override;

	/// <summary>
	/// カメラを設定する。
	/// </summary>
	void OnActivate() override;
	void OnDeactivate() override;

	/// <summary>
	/// カメラとステージを更新する。
	/// </summary>
	void OnUpdate(float deltaTime) override;


	void OnPostPhysicsUpdate() override;

	/// <summary>
	/// ステージを描画する。
	/// </summary>
	void OnRender(RenderContext& renderContext) override;

	/// <summary>
	/// ステージを破棄する。
	/// </summary>
	void OnUnload() override;

private:
	/// <summary>
	/// プレイヤーの車を追従するカメラ操作。
	/// </summary>
	void UpdateCamera();

private:
	Vector3 m_previousGravity = Vector3::Zero;
	AssetDatabase m_assetDatabase;
	CarDatabase m_carDatabase;
	StageDefinition m_stageDefinition;
	std::unique_ptr<Stage> m_stage;
	std::vector<RaceEntryDefinition> m_raceEntries;			//レース参加者の構成情報。
	CarManager m_carManager;								//車を管理するクラス。
	std::unique_ptr<PlayerController> m_playerController;	// プレイヤーの操作を管理する。
	std::string m_playerCarInstanceId;						// プレイヤーが操作する車のインスタンスID。
	TreasureBoxManager m_treasureBoxManager;				// 宝箱を管理する。
	CoinManager m_coinManager;								// コインを管理する。
};

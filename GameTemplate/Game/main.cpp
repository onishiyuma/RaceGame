#include "stdafx.h"
#include <cmath>
#include "system/system.h"
#include "Stage/StageLoader/StageDefinition.h"
#include "AssetDatabase.h"
#include "Stage/StageLoader/StageLoader.h"
#include"StageResourceLoader.h"
#include"Stage/Stage.h"
#include"Stage/StageBuilder.h"
#include"Scene/SceneManager.h"
#include"Scene/DebugScene.h"
#include "Scene/TitleScene.h"
#include "InGameHUD.h"

// K2EngineLowのグローバルアクセスポイント。
K2EngineLow* g_k2EngineLow = nullptr;

/// <summary>
/// メイン関数
/// </summary>
int WINAPI wWinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPWSTR lpCmdLine, int nCmdShow)
{
	// ゲームの初期化。
	InitGame(hInstance, hPrevInstance, lpCmdLine, nCmdShow, TEXT("Game"));

	//SceneManager* sceneManager = NewGO<SceneManager>(0);
	//sceneManager->Init(std::make_unique<TitleScene>());

	UIManager::CreateInstance();

	FadeManager::CreateInstance();
	LoadingUI::CreateInstance();
	FadeManager::GetInstance()->SetTargetFede(LoadingUI::GetInstance()->GetBackGround());
	FadeManager::GetInstance()->SetTargetFede(LoadingUI::GetInstance()->GetLoadingTire());
	GameSoundEngine::GetInstance()->CreateInstance();
	GameSoundEngine::GetInstance()->Init();

	auto test = NewGO<InGameHUD>(0);

	// ここからゲームループ。
	while (DispatchWindowMessage())
	{
		K2Engine::GetInstance()->Execute();

		UIManager::GetInstance()->Update();
		UIManager::GetInstance()->Render(g_graphicsEngine->GetRenderContext());

		FadeManager::GetInstance()->Update();

		LoadingUI::GetInstance()->Update();
		LoadingUI::GetInstance()->Render(g_graphicsEngine->GetRenderContext());

		GameSoundEngine::GetInstance()->Update();
	}

	K2Engine::DeleteInstance();

	return 0;
}


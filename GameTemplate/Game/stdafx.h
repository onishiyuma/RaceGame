#pragma once
#define _CRT_SECURE_NO_WARNINGS

// Windows.hのmin/maxマクロを無効にする。
#ifndef NOMINMAX
#define NOMINMAX
#endif

#include "k2EnginePreCompile.h"
using namespace nsK2EngineLow;
using namespace nsK2Engine;
// K2EngineLowのグローバルアクセスポイント
extern K2EngineLow* g_k2EngineLow;

// K2Engineのグローバルアクセスポイント
extern K2Engine* g_k2Engine;

#include "Src/Ui/UIManager.h"
#include "Src/Ui/UIAnimation.h"
#include "Src/Ui/UIAnimationSequence.h"
#include "Src/Fade/FadeManager.h"
#include "Src/Ui/LoadingUI.h"
#include "Src/Sound/GameSoundEngine.h"

const int ONE_PLAYER = -1;/*1人プレイ。*/
const int TWO_PLAYERS_LAYER_1P = 0;/*2人プレイ用レイアウトの1P側。*/
const int TWO_PLAYERS_LAYER_2P = 1;/*2人プレイ用レイアウトの2P側。*/

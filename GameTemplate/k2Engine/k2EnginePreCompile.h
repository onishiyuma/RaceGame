#pragma once
#define _CRT_SECURE_NO_WARNINGS


// #define COPY_RAYTRACING_FRAMEBUFFER		// 有効でレイトレの結果をフレームバッファに書き出す。

#include "k2EngineLowPreCompile.h"
using namespace nsK2EngineLow;
#include "collision/CollisionObject.h"
#include "graphics/RenderingEngine.h"
#include "ResourceManager.h"
#include "k2Engine.h"
#include "graphics/IRenderer.h"
#include "graphics/ModelRender.h"
#include "graphics/SpriteRender.h"
#include "graphics/SpriteAnimationRender.h"
#include "graphics/FontRender.h"
#include "graphics/light/SceneLight.h"
#include "nature/SkyCube.h"
#include "Level3DRender/Level3DRender.h"
#include "time/DelayTime.h"

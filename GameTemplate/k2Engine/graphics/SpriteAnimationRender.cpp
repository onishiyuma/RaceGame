#include "k2EnginePreCompile.h"
#include "SpriteAnimationRender.h"

namespace nsK2Engine
{
	//初期化
	void SpriteAnimationRender::Init(const char* filePath, const float w, const float h , AlphaBlendMode alphaBlendMode)
	{
		m_sprites.emplace_back();
		m_overallFrame++;

		//スプライトの初期化
		SpriteInitData spriteInitData;
		//ddsファイルのファイルパスの指定
		spriteInitData.m_ddsFilePath[0] = filePath;
		//シェーダーファイルのファイルパスの指定
		spriteInitData.m_fxFilePath = "Assets/shader/sprite.fx";
		//幅と高さの設定
		spriteInitData.m_width = w;
		spriteInitData.m_height = h;
		//描画モードを指定
		spriteInitData.m_alphaBlendMode = alphaBlendMode;
		//初期化
		m_sprites[m_overallFrame].Init(spriteInitData);
	}

	//更新処理
	void SpriteAnimationRender::Update()
	{
		//スプライトの更新処理
		for (auto& sprite : m_sprites)
		{
			sprite.Update(m_position, m_rotation, m_scale, m_pivot);
		}

		if (m_isPlay)
		{
			if (m_currentFrame <= m_overallFrame)
			{
				m_currentFrame += m_speed * g_gameTime->GetFrameDeltaTime();
			}
			else
			{
				m_currentFrame = 0;
			}
		}
	}

	//描画処理
	void SpriteAnimationRender::Draw(RenderContext& rc)
	{
		//レンダリングオブジェクトの追加
		if (!m_isDrawing) { return; }
		g_renderingEngine->AddRenderObject(this);
	}
}
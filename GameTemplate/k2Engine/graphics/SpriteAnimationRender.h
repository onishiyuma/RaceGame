#pragma once
#include <deque>

namespace nsK2Engine
{
	/// <summary>
	/// スプライトレンダー
	/// </summary>
	class SpriteAnimationRender : public IRenderer
	{
	public:
		/// <summary>
		/// 初期化
		/// </summary>
		/// <param name="filePath">ファイルパス</param>
		/// <param name="w">画像の横幅</param>
		/// <param name="h">画像の縦幅</param>
		void Init(const char* filePath, const float w, const float h, AlphaBlendMode alphaBlendMode = AlphaBlendMode_Trans);

		/// <summary>
		/// 座標を設定
		/// </summary>
		/// <param name="pos">座標</param>
		void SetPosition(const Vector3& pos)
		{
			m_position = pos;
		}
		void SetPosition(float x, float y, float z)
		{
			m_position.Set(x, y, z);
		}

		/// <summary>
		/// 座標を取得
		/// </summary>
		/// <returns>座標</returns>
		const Vector3& GetPosition() const
		{
			return m_position;
		}

		/// <summary>
		/// 大きさを設定
		/// </summary>
		/// <param name="scale">大きさ</param>
		void SetScale(const Vector3& scale)
		{
			m_scale = scale;
		}
		void SetScale(float x, float y, float z)
		{
			m_scale.Set(x, y, z);
		}

		/// <summary>
		/// 大きさを取得
		/// </summary>
		/// <returns>大きさ</returns>
		const Vector3& GetScale() const
		{
			return m_scale;
		}

		/// <summary>
		/// 回転を設定
		/// </summary>
		/// <param name="rot">回転</param>
		void SetRotation(const Quaternion& rot)
		{
			m_rotation = rot;
		}

		/// <summary>
		/// 回転を取得
		/// </summary>
		/// <returns>回転</returns>
		const Quaternion& GetRotation() const
		{
			return m_rotation;
		}

		/// <summary>
		/// ピボットを設定
		/// </summary>
		/// <param name="pivot">ピボット</param>
		void SetPivot(const Vector2& pivot)
		{
			m_pivot = pivot;
		}

		/// <summary>
		/// ピボットを取得
		/// </summary>
		/// <returns>ピボット</returns>
		const Vector2& GetPivot() const
		{
			return m_pivot;
		}

		/// <summary>
		/// 乗算カラーを設定
		/// </summary>
		/// <param name="mulColor">乗算カラー</param>
		void SetMulColor(const Vector4& mulColor)
		{
			for (int i = 0; i < m_overallFrame; i++)
			{
				m_sprites[i].SetMulColor(mulColor);
			}
		}

		/// <summary>
		/// 乗算カラーを取得
		/// </summary>
		/// <returns>乗算カラー</returns>
		const Vector4& GetMulColor() const
		{
			return m_sprites[0].GetMulColor();
		}

		/// <summary>
		/// スプライトの描画を有効化
		/// </summary>
		void EnableDraw()
		{
			m_isDrawing = true;
		}

		/// <summary>
		/// スプライトの描画を無効化
		/// </summary>
		void DisableDraw()
		{
			m_isDrawing = false;
		}

		/// <summary>
		/// 再生速度の設定
		/// <param name="speed">再生速度</param>
		/// </summary>
		void SetPlaySpeed(float speed)
		{
			m_speed = speed;
		}

		/// <summary>
		/// 再生速度の取得
		/// </summary>
		/// <returns>再生速度</returns>
		float GetPlaySpeed() const
		{
			return m_speed;
		}

		/// <summary>
		/// 再生
		/// </summary>
		void Play()
		{
			m_isPlay = true;
		}

		/// <summary>
		/// 一時停止
		/// </summary>
		void Stop()
		{
			m_isPlay = false;
		}

		/// <summary>
		/// リセット
		/// </summary>
		void Reset()
		{
			m_currentFrame = 0;
		}

		/// <summary>
		/// 現在のフレームの取得
		/// </summary>
		float GetCurrentFrame() const
		{
			return m_currentFrame;
		}

		/// <summary>
		/// 全体フレームの取得
		/// </summary>
		int GetOverallFrame() const
		{
			return m_overallFrame;
		}

		/// <summary>
		/// 更新処理
		/// </summary>
		void Update();
		
		/// <summary>
		/// 描画処理
		/// </summary>
		/// <param name="rc">レンダーコンテキスト</param>
		void Draw(RenderContext& rc);
		
	private:

		/// <summary>
		/// スプライトアニメーションの描画
		/// </summary>
		/// <param name="rc">レンダーコンテキスト</param>
		void OnRenderSpriteAnimation(RenderContext& rc) override
		{
			m_sprites[(int)m_currentFrame].Draw(rc);
		}

		std::deque<Sprite> m_sprites;									//スプライト
		Vector3 m_position = Vector3::Zero;								//座標
		Quaternion m_rotation = Quaternion::Identity;					//回転
		Vector3 m_scale = Vector3::One;									//拡大率
		Vector2 m_pivot = Sprite::DEFAULT_PIVOT;						//ピボット
		bool m_isDrawing = true;										//描画するか？(デフォルトは描画する)
		bool m_isPlay = false;											//再生しているか？
		int m_overallFrame = -1;										//全体フレーム
		float m_speed = 1.0f;											//再生速度
		float m_currentFrame = 0;										//現在のフレーム
	};
}


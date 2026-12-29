#pragma once
/**
 * @file UIManager.h。
 * @brief UIマネージャークラス。
 * @author Tanimoto。
 * @date 2026/10/13。
 */

/*UI全体を管理するクラス。*/
class UIManager : public Noncopyable
{
private:
	UIManager() {};/*コンストラクタ。*/

public:
	~UIManager() {};/*デストラクタ。*/

public:/*メンバ関数。*/
	void Update();/*UIの更新。*/
	void Render(RenderContext& rc);/*UIの描画。*/

public:/*メンバ関数。*/

	/**
	 * @brief 描画するUIの追加。
	 * @param ui 描画するUI。
	 * @param order 描画順序。
	 */
	template <typename T>
	inline void AddUI(T* ui, int order = 0)
	{
		m_uiList.at(order).push_back(CreateUIEntry(ui));
	}

	template <typename T>
	void AddUIs(T& uis, int order = 0)
	{
		for (auto& ui : uis)
		{
			AddUI(ui.get(), order);
		}
	}

	/**
	 * @brief 描画しているUIの削除。
	 * @param ui 描画しているUI。
	 */
	template <typename T>
	void DeleteUI(T* ui)
	{
		for (auto& uiList : m_uiList) {
			auto it = std::find_if(uiList.begin(), uiList.end(),
				[ui](const UIListEntry& entry) { return entry.renderer == ui; });
			if (it != uiList.end()) {
				g_renderingEngine->DeleteRenderObject(it->renderer);
				uiList.erase(it);
				break; /*削除が完了したらループを抜ける。*/
			}
		}
	}

	template <typename T>
	void DeleteUIs(T& uis)
	{
		for (auto& ui : uis)
		{
			DeleteUI(ui.get());
		}
	}

	/**
	 * @brief UIの描画を有効化。
	 * @param ui 描画するUI。
	 */
	template <typename T>
	void EnableDrawUI(T* ui)
	{
		for (auto& uiList : m_uiList) {
			auto it = std::find_if(uiList.begin(), uiList.end(),
				[ui](const UIListEntry& entry) { return entry.renderer == ui; });
			if (it != uiList.end()) {
				it->setDrawing(it->renderer, true);
				break; // 削除が完了したらループを抜ける
			}
		}
	}

	/**
	 * @brief UIの描画を無効化。
	 * @param ui 描画しているUI。
	 */
	template <typename T>
	void DisableDrawUI(T* ui)
	{
		for (auto& uiList : m_uiList) {
			auto it = std::find_if(uiList.begin(), uiList.end(),
				[ui](const UIListEntry& entry) { return entry.renderer == ui; });
			if (it != uiList.end()) {
				it->setDrawing(it->renderer, false);
				break; // 削除が完了したらループを抜ける
			}
		}
	}

public:/*シングルトン用のメンバ関数。*/

	/**
	 * @brief シングルトンインスタンスの生成。
	 */
	inline static void CreateInstance()
	{
		if (m_instance != nullptr) { return; }
		m_instance = new UIManager();
	}

	/**
	 * @brief シングルトンインスタンスの削除。
	 */
	inline static void DeleteInstance()
	{
		if (m_instance == nullptr) { return; }
		delete m_instance;
		m_instance = nullptr;
	}

	/**
	 * @brief シングルトンインスタンスの取得。
	 * @return シングルトンインスタンス。
	 */
	inline static UIManager* GetInstance()
	{
		return m_instance;
	}

private:/*メンバ変数。*/
	struct UIListEntry
	{
		IRenderer* renderer;
		void (*update)(IRenderer*);
		void (*draw)(IRenderer*, RenderContext&);
		void (*setDrawing)(IRenderer*, bool);
	};

	template <typename T>
	static UIListEntry CreateUIEntry(T* ui)
	{
		return {
			ui,
			[](IRenderer* renderer) { static_cast<T*>(renderer)->Update(); },
			[](IRenderer* renderer, RenderContext& rc) { static_cast<T*>(renderer)->Draw(rc); },
			[](IRenderer* renderer, bool enabled) {
				auto* typedRenderer = static_cast<T*>(renderer);
				if (enabled) {
					typedRenderer->EnableDraw();
				}
				else {
					typedRenderer->DisableDraw();
				}
			}
		};
	}

	typedef std::list<UIListEntry> UIList;/*UIの描画リスト。*/
	std::array<UIList, 10> m_uiList;/*UIの描画リスト。*/

private:/*シングルトン用の変数。*/
	static UIManager* m_instance;/*シングルトンインスタンス。*/
};


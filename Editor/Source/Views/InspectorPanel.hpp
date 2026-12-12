#pragma once
#include <Common.hpp>

namespace MultiStation {

	class InspectorPanel : public IDrawable {

	public:
		InspectorPanel(void) noexcept;


		void Draw(void) noexcept override;

		void SetEngineContext(EngineContext& ctx) noexcept;

		void SetSelectedEntity(EntID entity) noexcept;

		void SetOnAddComponentCallback(std::function<void(EntID, CompID)> callback) noexcept;

		EntID GetSelectedEntity(void) const noexcept;

	private:

		void DrawElements(void) noexcept;
		void DrawAddComponent(void) noexcept;
	private:
		EntID m_SelectedEntity = nullEntity;
		EngineContext* m_context;
		
		std::function<void(EntID, CompID)> m_onAddComponentCallback;
	};



}

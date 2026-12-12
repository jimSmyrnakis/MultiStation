#include "Module.hpp"
#include "Views/EditorRenderViewport.hpp"
namespace MultiStation {
	void Renderer3DDSModule::Init(EngineContext& context) noexcept {
		m_system = new Renderer3DDS(context);
		m_view = new EditorRenderViewport;
		Editor::AddDrawable(m_view);
	}


	void Renderer3DDSModule::Fini(EngineContext& context) noexcept {
		if (m_view) {
			Editor::RemoveDrawable(m_view);
			delete m_view;
			m_view = nullptr;
		}
		delete m_system;
		m_system = nullptr;
	}


	ISystem& Renderer3DDSModule::GetSystem(void) noexcept {
		return *m_system;
	}

}

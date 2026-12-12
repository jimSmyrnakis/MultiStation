#include "EditorLayer.hpp"
#include <Platform.hpp>
namespace MultiStation {

	EditorLayer::EditorLayer(void) : Layer("EditorLayer") , m_toolbox(m_IconRegistry) {
		MS_ENGINE_INFO("EditorLayer::EditorLayer : EditorLayer created");
	}

	void EditorLayer::AddDrawable(IDrawable* drawable) {
		if (drawable == nullptr) {
			MS_ENGINE_WARN("EditorLayer::AddDrawable : drawable is nullptr");
			return;
		}
		if (HasDrawable(drawable)) {
			MS_ENGINE_WARN("EditorLayer::AddDrawable : drawable already exists");
			return;
		}
		m_drawables.push_back(drawable);
	}

	void EditorLayer::RemoveDrawable(IDrawable* drawable) {
		if (drawable == nullptr) {
			MS_ENGINE_WARN("EditorLayer::RemoveDrawable : drawable is nullptr");
			return;
		}
		auto it = std::find(m_drawables.begin(), m_drawables.end(), drawable);
		if (it != m_drawables.end()) {
			m_drawables.erase(it);
		}
		else {
			MS_ENGINE_WARN("EditorLayer::RemoveDrawable : drawable not found");
		}
	}

	bool EditorLayer::HasDrawable(IDrawable* drawable) {
		if (drawable == nullptr) {
			MS_ENGINE_WARN("EditorLayer::HasDrawable : drawable is nullptr");
			return false;
		}
		auto it = std::find(m_drawables.begin(), m_drawables.end(), drawable);
		return it != m_drawables.end();
	}

	void EditorLayer::DrawToolbox(void)
	{
		ImGuiViewport* viewport = ImGui::GetMainViewport();

		const float height = ImGui::GetFrameHeightWithSpacing()
			+ ImGui::GetStyle().WindowPadding.y * 2.0f;

		ImGuiWindowFlags flags =
			ImGuiWindowFlags_NoScrollbar |
			ImGuiWindowFlags_NoScrollWithMouse |
			ImGuiWindowFlags_NoSavedSettings;

		if (ImGui::BeginViewportSideBar(
			"##EditorToolbox",
			viewport,
			ImGuiDir_Up,
			height,
			flags))
		{
			
			m_toolbox.DrawTools();

			
		}

		ImGui::End();
	}

	void EditorLayer::DrawStatusBar(void)
	{
		const ImGuiWindowFlags flags =
			ImGuiWindowFlags_NoScrollbar |
			ImGuiWindowFlags_NoScrollWithMouse |
			ImGuiWindowFlags_NoSavedSettings |
			ImGuiWindowFlags_NoDocking;

		const float height = ImGui::GetFrameHeight();

		ImGui::PushStyleVar(
			ImGuiStyleVar_WindowPadding,
			ImVec2(8.0f, 3.0f)
		);

		if (ImGui::BeginViewportSideBar(
			"##EditorStatusBar",
			ImGui::GetMainViewport(),
			ImGuiDir_Down,
			height,
			flags))
		{
			ImGui::TextUnformatted("Ready");

			ImGui::SameLine();
			ImGui::TextUnformatted("|");

			ImGui::SameLine();
			ImGui::TextUnformatted("Errors: 0");
		}

		ImGui::End();
		ImGui::PopStyleVar();
	}

	void EditorLayer::Draw(void) {
		ImGui::BeginMainMenuBar();
		
		ImGui::EndMainMenuBar();

		DrawToolbox();

		for (auto& drawable : m_drawables) {
			if (drawable != nullptr) {
				drawable->Draw();
			}
			else {
				MS_ENGINE_WARN("EditorLayer::Draw : drawable is nullptr");
			}
		}

		DrawStatusBar();

	}

	void EditorLayer::OnAttach(void) noexcept {
		
	}

	void EditorLayer::OnDetach(void) noexcept {
		
	}

	void EditorLayer::OnEvent(Event& event)noexcept {

	}

	void EditorLayer::OnUIRender(float dt)noexcept {
		// Draw all the drawables in the EditorManager.
		Draw();
	}

	
	IInspectable* EditorLayer::GetInspectable(ObjID id)  {
		return m_InspectorRegistry.GetInspectable(id);
	}

	
	bool EditorLayer::HasInspectable(ObjID id)  {
		return m_InspectorRegistry.HasInspectable(id);
	}



	void EditorLayer::AddIcon(const std::string& name, const std::string& path) noexcept {
		m_IconRegistry.AddIcon(name, path);
	}

	ImTextureID EditorLayer::GetIcon(const std::string& name) noexcept{
		return m_IconRegistry.GetIcon(name);
	}

	bool EditorLayer::HasIcon(const std::string& name) noexcept{
		return m_IconRegistry.HasIcon(name);
	}





	void EditorLayer::RegisterTool(const std::string& name) noexcept {
		m_toolbox.RegisterTool(name);
	}

	void EditorLayer::AddActionTool(const std::string& name, std::function<void(void)> action) noexcept {
		m_toolbox.AddActionTool(name, action);
	}
}

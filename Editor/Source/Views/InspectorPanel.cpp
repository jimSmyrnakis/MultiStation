#include "InspectorPanel.hpp"
#include <Media.hpp>
namespace MultiStation {
    static void BeginStyle()
    {
        // Layout
        ImGui::PushStyleVar(
            ImGuiStyleVar_WindowPadding, ImVec2(8.0f, 8.0f));

        ImGui::PushStyleVar(
            ImGuiStyleVar_FramePadding, ImVec2(6.0f, 4.0f));

        ImGui::PushStyleVar(
            ImGuiStyleVar_ItemSpacing, ImVec2(8.0f, 6.0f));

        ImGui::PushStyleVar(
            ImGuiStyleVar_FrameRounding, 4.0f);

        ImGui::PushStyleVar(
            ImGuiStyleVar_ChildRounding, 4.0f);

        ImGui::PushStyleVar(
            ImGuiStyleVar_ChildBorderSize, 1.0f);

        // Backgrounds
        ImGui::PushStyleColor(
            ImGuiCol_WindowBg,
            ImVec4(0.125f, 0.133f, 0.150f, 1.0f));

        ImGui::PushStyleColor(
            ImGuiCol_ChildBg,
            ImVec4(0.145f, 0.153f, 0.170f, 1.0f));

        ImGui::PushStyleColor(
            ImGuiCol_Border,
            ImVec4(0.25f, 0.27f, 0.31f, 1.0f));

        // Text
        ImGui::PushStyleColor(
            ImGuiCol_Text,
            ImVec4(0.88f, 0.90f, 0.92f, 1.0f));

        // Component headers
        ImGui::PushStyleColor(
            ImGuiCol_Header,
            ImVec4(0.19f, 0.24f, 0.31f, 1.0f));

        ImGui::PushStyleColor(
            ImGuiCol_HeaderHovered,
            ImVec4(0.23f, 0.28f, 0.36f, 1.0f));

        ImGui::PushStyleColor(
            ImGuiCol_HeaderActive,
            ImVec4(0.28f, 0.34f, 0.43f, 1.0f));

        // Input fields
        ImGui::PushStyleColor(
            ImGuiCol_FrameBg,
            ImVec4(0.20f, 0.22f, 0.25f, 1.0f));

        ImGui::PushStyleColor(
            ImGuiCol_FrameBgHovered,
            ImVec4(0.25f, 0.28f, 0.33f, 1.0f));

        ImGui::PushStyleColor(
            ImGuiCol_FrameBgActive,
            ImVec4(0.29f, 0.34f, 0.42f, 1.0f));

        // Buttons
        ImGui::PushStyleColor(
            ImGuiCol_Button,
            ImVec4(0.19f, 0.24f, 0.31f, 1.0f));

        ImGui::PushStyleColor(
            ImGuiCol_ButtonHovered,
            ImVec4(0.23f, 0.28f, 0.36f, 1.0f));

        ImGui::PushStyleColor(
            ImGuiCol_ButtonActive,
            ImVec4(0.28f, 0.34f, 0.43f, 1.0f));

        ImGui::PushStyleVar(
            ImGuiStyleVar_PopupRounding, 6.0f);

        ImGui::PushStyleVar(
            ImGuiStyleVar_PopupBorderSize, 1.0f);

        ImGui::PushStyleColor(
            ImGuiCol_PopupBg,
            ImVec4(0.157f, 0.169f, 0.192f, 1.0f));

        ImGui::PushStyleColor(
            ImGuiCol_TextDisabled,
            ImVec4(0.58f, 0.62f, 0.67f, 1.0f));
    }

    static void EndStyle()
    {
        ImGui::PopStyleColor(15);
        ImGui::PopStyleVar(8);
    }


    static void DrawTreeNodeIcon(ImTextureID texture) noexcept
    {
        const ImVec2 min = ImGui::GetItemRectMin();
        const ImVec2 max = ImGui::GetItemRectMax();

        const float size = ImGui::GetFontSize();

        const float x =
            min.x + ImGui::GetTreeNodeToLabelSpacing();

        const float y =
            min.y + (max.y - min.y - size) * 0.5f;

        ImGui::GetWindowDrawList()->AddImage(
            texture,
            ImVec2(x, y),
            ImVec2(x + size, y + size)
        );
    }
















    InspectorPanel::InspectorPanel(void) noexcept : IDrawable() {
        m_SelectedEntity = nullEntity;
        m_context = nullptr;
        

    }

	void InspectorPanel::SetOnAddComponentCallback(std::function<void(EntID, CompID)> callback) noexcept
	{
		m_onAddComponentCallback = callback;
	}

	void InspectorPanel::Draw() noexcept
	{
		BeginStyle();

		ImGui::Begin(
			"Inspector",
			nullptr,
			ImGuiWindowFlags_NoCollapse
		);

		DrawElements();
		DrawAddComponent();

		ImGui::End();

		EndStyle();
	}

    void InspectorPanel::DrawAddComponent(void) noexcept
    {
        static ImGuiTextFilter filter;
		Scene* scene = m_context->GetSceneManager().GetCurrentScene();
		if (!scene)
			return;
        if (ImGui::Button(
            "+ Add Component",
            ImVec2(-1.0f, 30.0f)))
        {
            filter.Clear();
            ImGui::OpenPopup("AddComponentPopup");
        }

        ImGui::SetNextWindowSize(
            ImVec2(280.0f, 0.0f),
            ImGuiCond_Appearing
        );

        if (ImGui::BeginPopup("AddComponentPopup"))
        {
            if (ImGui::IsWindowAppearing())
                ImGui::SetKeyboardFocusHere();

            filter.Draw("##SearchComponents", -1.0f);

            ImGui::Separator();

            ImGui::TextDisabled("Available components");

            ImGui::BeginChild(
                "##ComponentList",
                ImVec2(0.0f, 200.0f)
            );

            for (const auto& ids : scene->GetRegisteredComponents())
            {
				std::string name = scene->GetName(ids);
				if (scene->HasComponent(m_SelectedEntity, ids))
					continue;
                if (!filter.PassFilter(name.c_str()))
                    continue;
                const float iconSize = ImGui::GetFontSize();
                if (Editor::HasIcon(name))
                    ImGui::Image(
                        Editor::GetIcon(name),
                        ImVec2(iconSize, iconSize)
                    );

                ImGui::SameLine();

                if (ImGui::Selectable(name.c_str()))
                {
                    if (m_onAddComponentCallback)
                        m_onAddComponentCallback(m_SelectedEntity, ids);

                    ImGui::CloseCurrentPopup();
                    break;
                }
            }

            ImGui::EndChild();
            ImGui::EndPopup();
        }
    }

	void InspectorPanel::SetEngineContext(EngineContext& ctx) noexcept {
		m_context = &ctx;
	}

	void InspectorPanel::SetSelectedEntity(EntID entity) noexcept {
		m_SelectedEntity = 
			entity;
	}

	EntID InspectorPanel::GetSelectedEntity(void) const noexcept {
		return m_SelectedEntity;
	}

	void InspectorPanel::DrawElements(void) noexcept {
		// if there is no context or no selected entity, we don't draw anything
		if (m_context == nullptr || m_SelectedEntity == nullEntity) {
			return;
		}

		// now take the selected entity and draw its Entity Components
		// 0. Take the scene
		Scene* scene = m_context->GetSceneManager().GetCurrentScene();

		// 1. take from scene the components ids of this entity 
		std::span<const CompID> ids = scene->GetEntityComponentsIDs(m_SelectedEntity);
		// 2. for each component draw
		IInspectable* inspectable = nullptr;
		void* data = nullptr;
		for (auto id : ids) {
            // 2.0 check if this component exist's on entity
			if (!scene->HasComponent(m_SelectedEntity, id))
				continue;
			// 2.1 take the data
			data = scene->GetComponent(id, m_SelectedEntity);
			// 2.2 take obj common id
			ObjID obj_id;
			if (!ObjectMap::GetComponentObjectMap(id, obj_id))
				continue;
			// 2.3 now take inspectable
			inspectable = Editor::GetInspectable(obj_id);
			// 2.4 draw element
			if (data && inspectable) {
                const float iconSize = ImGui::GetFontSize();

                ImGui::Image(
                    Editor::GetIcon(scene->GetName(id)),
                    ImVec2(iconSize, iconSize)
                );

                ImGui::SameLine();
                if (!ImGui::CollapsingHeader(
                    scene->GetName(id).c_str(),
                    ImGuiTreeNodeFlags_DefaultOpen))
                {
                    continue;
                }
                

                ImGui::PushStyleVar(
                    ImGuiStyleVar_ItemSpacing,
                    ImVec2(8.0f, 6.0f)
                );

                ImGui::BeginChild(
                    std::string(scene->GetName(id) + "EntityInspector").c_str(),
                    ImVec2(0.0f, 110.0f),
                    ImGuiChildFlags_Borders
                );

				inspectable->DrawElement(data);

                ImGui::EndChild();

                ImGui::PopStyleVar();
			}
		}
		
	}

    
	
}

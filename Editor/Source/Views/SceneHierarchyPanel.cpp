#include "SceneHierarchyPanel.hpp"
#include <Common.hpp>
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
    }

    static void EndStyle()
    {
        ImGui::PopStyleColor(13);
        ImGui::PopStyleVar(6);
    }




    static void DrawBadge(
        const ImVec2& position,
        const char* text,
        ImU32 background,
        ImU32 foreground) noexcept
    {
        ImDrawList* drawList = ImGui::GetWindowDrawList();

        const ImVec2 textSize = ImGui::CalcTextSize(text);
        const ImVec2 padding(6.0f, 2.0f);

        const ImVec2 size(
            textSize.x + padding.x * 2.0f,
            textSize.y + padding.y * 2.0f
        );

        drawList->AddRectFilled(
            position,
            ImVec2(position.x + size.x, position.y + size.y),
            background,
            4.0f
        );

        drawList->AddText(
            ImVec2(
                position.x + padding.x,
                position.y + padding.y
            ),
            foreground,
            text
        );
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











    SceneHierarchyPanel::SceneHierarchyPanel(void) noexcept
    {
    }

    void SceneHierarchyPanel::DrawInactiveScene(Scene& scene) noexcept
    {
        ImGui::PushID(&scene);

        const ImGuiTreeNodeFlags flags =
            ImGuiTreeNodeFlags_SpanAvailWidth |
            ImGuiTreeNodeFlags_Leaf |
            ImGuiTreeNodeFlags_NoTreePushOnOpen |
            ImGuiTreeNodeFlags_FramePadding;
        std::string node_name = "    Scene###Scene";
        if (scene.IsDirty()) {
            node_name = "    Scene*###Scene*";
        }
        const bool opened = ImGui::TreeNodeEx(node_name.c_str(), flags);
        DrawTreeNodeIcon(Editor::GetIcon<Scene>());
        // Capture the tree node rectangle, NOT the text rectangle.
        const ImVec2 min = ImGui::GetItemRectMin();
        const ImVec2 max = ImGui::GetItemRectMax();

        if (ImGui::IsItemClicked(ImGuiMouseButton_Left))
        {
            if (m_OnActiveSceneChanged)
                m_OnActiveSceneChanged(scene.GetUUID());
        }

        ImGui::SameLine();
        ImGui::TextColored(
            ImVec4(0.88f, 0.49f, 0.49f, 1.0f),
            "Inactive"
        );

        char badge[64];

        std::snprintf(
            badge,
            sizeof(badge),
            "UUID %llu",
            static_cast<unsigned long long>(scene.GetUUID())
        );

        const ImVec2 textSize = ImGui::CalcTextSize(badge);

        const float badgeWidth = textSize.x + 12.0f;
        const float badgeHeight = textSize.y + 4.0f;

        DrawBadge(
            ImVec2(
                max.x - badgeWidth - 6.0f,
                min.y + (max.y - min.y - badgeHeight) * 0.5f
            ),
            badge,
            IM_COL32(52, 56, 64, 255),
            IM_COL32(180, 189, 203, 255)
        );


        ImGui::PopID();
    }

    void SceneHierarchyPanel::DrawActiveScene(void) noexcept {
        Scene* scene =
            m_EngineContext->GetSceneManager().GetCurrentScene();

        if (!scene)
            return;

        ImGui::PushID(scene);

        const ImGuiTreeNodeFlags flags =
            ImGuiTreeNodeFlags_SpanAvailWidth |
            ImGuiTreeNodeFlags_OpenOnArrow |
            ImGuiTreeNodeFlags_OpenOnDoubleClick |
            ImGuiTreeNodeFlags_DefaultOpen |
            ImGuiTreeNodeFlags_FramePadding;
        std::string node_name = "    Scene###Scene";
        if (scene->IsDirty()) {
            node_name = "    Scene*###Scene*";
        }
        const bool opened = ImGui::TreeNodeEx(node_name.c_str(), flags);
        DrawTreeNodeIcon(Editor::GetIcon<Scene>());

        // Capture the tree node rectangle, NOT the text rectangle.
        const ImVec2 min = ImGui::GetItemRectMin();
        const ImVec2 max = ImGui::GetItemRectMax();

        if (ImGui::IsItemClicked(ImGuiMouseButton_Left))
        {
            if (m_OnActiveSceneChanged)
                m_OnActiveSceneChanged(scene->GetUUID());
        }

        ImGui::SameLine();

        ImGui::TextColored(
            ImVec4(0.47f, 0.79f, 0.58f, 1.0f),
            "Active"
        );

        char badge[64];

        std::snprintf(
            badge,
            sizeof(badge),
            "UUID %llu",
            static_cast<unsigned long long>(scene->GetUUID())
        );

        const ImVec2 textSize = ImGui::CalcTextSize(badge);

        const float badgeWidth = textSize.x + 12.0f;
        const float badgeHeight = textSize.y + 4.0f;

        DrawBadge(
            ImVec2(
                max.x - badgeWidth - 6.0f,
                min.y + (max.y - min.y - badgeHeight) * 0.5f
            ),
            badge,
            IM_COL32(52, 56, 64, 255),
            IM_COL32(180, 189, 203, 255)
        );


        if (opened)
        {
            for (EntID entity : scene->GetChildren(rootEntity))
            {
                DrawEntityNode(*scene, entity);
            }

            ImGui::TreePop();
        }

        ImGui::PopID();

    }

	void SceneHierarchyPanel::SetOnActiveSceneChanged(std::function<void(UUID)> callback) 
	{

		m_OnActiveSceneChanged = std::move(callback);
	}

    void SceneHierarchyPanel::DrawContextMenu(void) noexcept
    {
        const ImGuiPopupFlags flags =
            ImGuiPopupFlags_MouseButtonRight |
            ImGuiPopupFlags_NoOpenOverItems;

        if (ImGui::BeginPopupContextWindow(nullptr, flags))
        {
            if (ImGui::MenuItem("Create Root Entity"))
            {
                m_SelectedEntity = rootEntity;

                m_LastAction =
                    SceneHierarchyAction::CreateRootEntity;

                if (m_ActionRightClick)
                    m_ActionRightClick();
            }

            ImGui::EndPopup();
        }
    }

    void SceneHierarchyPanel::SetActionCreateScene(std::function<void()> callback) {
        m_ActionCreateScene = callback;
    }

    void SceneHierarchyPanel::DrawAddSceneButton(void) noexcept {
        if (ImGui::Button("+")) {
			
				if (m_ActionCreateScene) {
					m_ActionCreateScene();
				}
				
			
        }
    }

    void SceneHierarchyPanel::Draw(void) noexcept
    {
        BeginStyle();

        if (ImGui::Begin("Scene Hierarchy"))
        {
            DrawAddSceneButton();
            auto& sceneManager =
                m_EngineContext->GetSceneManager();

            Scene* activeScene =
                sceneManager.GetCurrentScene();


            for (auto scene : sceneManager.GetScenes())
            {
                if (scene && scene != activeScene)
                {
                    DrawInactiveScene(*scene);
                }
                else if (scene == activeScene) {
                    DrawActiveScene();
                }
            }

            if (activeScene)
            {
                DrawContextMenu();
            }
        }

        ImGui::End();

        EndStyle();
    }


    void SceneHierarchyPanel::SetEngineContext(
        EngineContext& ctx) noexcept
    {
        m_EngineContext = &ctx;
    }


    void SceneHierarchyPanel::DrawEntityNode(
        Scene& scene,
        EntID entity) noexcept
    {
        const auto children = scene.GetChildren(entity);

        ImGuiTreeNodeFlags flags =
            ImGuiTreeNodeFlags_OpenOnArrow |
            ImGuiTreeNodeFlags_OpenOnDoubleClick |
            ImGuiTreeNodeFlags_SpanAvailWidth;

        if (children.empty())
            flags |= ImGuiTreeNodeFlags_Leaf;


        // Optional:
        // κρατάμε selected state οπτικά.
        if (m_SelectedEntity == entity)
            flags |= ImGuiTreeNodeFlags_Selected;


        char label[64];

        std::snprintf(
            label,
            sizeof(label),
            "   Entity %llu",
            static_cast<unsigned long long>(entity)
        );


        const bool opened =
            ImGui::TreeNodeEx(
                reinterpret_cast<void*>(
                    static_cast<uintptr_t>(entity)
                    ),
                flags,
                "%s",
                label 
            );

        DrawTreeNodeIcon(Editor::GetIcon<Component::Entity>());

        // Normal left click -> selection only.
        if (ImGui::IsItemClicked(ImGuiMouseButton_Left))
        {
            m_SelectedEntity = entity;

            
			if (m_ActionLeftClick)
				m_ActionLeftClick();
        }
        // drag source
        Editor::BeginDrag<EntID>(new EntID(entity) );

        EntID* val = Editor::AcceptDrop<EntID>();
        if (m_ActionDropEnt && val) {
            m_SelectedEntity = entity;
            m_ActionDropEnt(val);
        }

        // Right click πάνω στη συγκεκριμένη entity.
        if (ImGui::BeginPopupContextItem())
        {
            if (ImGui::MenuItem("Create Child Entity"))
            {
                m_SelectedEntity = entity;
                m_LastAction =
                    SceneHierarchyAction::CreateChildEntity;

                if (m_ActionRightClick)
                    m_ActionRightClick();
            }


            if (ImGui::MenuItem("Create Root Entity"))
            {
                m_SelectedEntity = rootEntity;
                m_LastAction =
                    SceneHierarchyAction::CreateRootEntity;

                if (m_ActionRightClick)
                    m_ActionRightClick();
            }


            ImGui::Separator();


            if (ImGui::MenuItem("Remove Entity"))
            {
                m_SelectedEntity = entity;
                m_LastAction =
                    SceneHierarchyAction::RemoveEntity;

                if (m_ActionRightClick)
                    m_ActionRightClick();
            }

            ImGui::EndPopup();
        }


        if (opened)
        {
            for (EntID child : children)
            {
                DrawEntityNode(scene, child);
            }

            ImGui::TreePop();
        }
    }


    void SceneHierarchyPanel::SetActionRightClick(
        std::function<void()> callback)
    {
        m_ActionRightClick = std::move(callback);
    }

	void SceneHierarchyPanel::SetActionLeftClick(
		std::function<void()> callback)
	{
		m_ActionLeftClick = std::move(callback);
	}

    EntID SceneHierarchyPanel::GetSelectedEntity() const noexcept
    {
        return m_SelectedEntity;
    }

    void SceneHierarchyPanel::SetActionDropEntity(std::function<void(EntID* entity)> callback) {
        m_ActionDropEnt = callback;
    }

    SceneHierarchyAction
        SceneHierarchyPanel::GetLastAction() const noexcept
    {
        return m_LastAction;
    }

}

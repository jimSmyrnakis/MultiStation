#include "AssetBroswer.hpp"
#include <ImGui.hpp>
#include <Platform.hpp>
#include <IO.hpp>
namespace MultiStation {

    static void BeginStyle(void);

    static void EndStyle(void);

	AssetBroswer::AssetBroswer(EngineContext& context) noexcept : m_context(context) {

	}

    void AssetBroswer::SetSelectAssetCallback(std::function<void(UUID&)> callback) noexcept {
        m_selectedAssetCallback = callback;
    }

    int index = 0;
    bool AssetBroswer::DrawElement(
        const std::string& name,
        const ImTextureID& icon) noexcept
    {
        
        constexpr float buttonSize = 100.0f;

        const float spacing = ImGui::GetStyle().ItemSpacing.x;
        const float availableWidth = ImGui::GetContentRegionAvail().x;

        const int columns = std::max(
            1,
            static_cast<int>(
                (availableWidth + spacing) /
                (buttonSize + spacing)
                )
        );
        
		if (index % columns != 0) {
			ImGui::SameLine();
            
        }



        ImGui::Button(name.c_str(), ImVec2(100.0f, 100.0f));

        

        const bool doubleClicked =
            ImGui::IsItemHovered() &&
            ImGui::IsMouseDoubleClicked(ImGuiMouseButton_Left);

        const ImVec2 pos = ImGui::GetItemRectMin();

        ImGui::GetWindowDrawList()->AddImage(
            icon,
            ImVec2(pos.x + 18.0f, pos.y + 8.0f),
            ImVec2(pos.x + 82.0f, pos.y + 72.0f)
        );


        
        ++index;
        return doubleClicked;
    }
    
	void AssetBroswer::Draw(void) noexcept{
        BeginStyle();
        if (ImGui::Begin("Assets")) {
            DrawToolBox();

            ImGui::BeginChild(
                "##AssetGrid",
                ImVec2(0.0f, 0.0f)
            );
            DrawElement("Save", Editor::GetIcon("Save"));
            AssetRepository& repo = m_context.GetAssetManager().GetRepo();
            auto assets_view = repo.FindAllAssets();
            for (UUID id : assets_view) {

                AssetRecord rec;
                if (!repo.FindAssetBy(id, rec)) continue;
                IO::FileInfo info;
                if (IO::Info(rec.path, info) != ErrorCode::SUCCESS) continue;
                if (DrawElement(info.name, Editor::GetIcon("Save"))) {
                    if (m_selectedAssetCallback)
                        m_selectedAssetCallback(id);

                }

            }

            ImGui::EndChild();
        }
        ImGui::End();
        
        EndStyle();
        index = 0;
	}


    void AssetBroswer::DrawToolBox(void) noexcept
    {
        constexpr float buttonWidth = 90.0f;

        const float spacing = ImGui::GetStyle().ItemSpacing.x;

        const float inputWidth = std::max(
            1.0f,
            ImGui::GetContentRegionAvail().x
            - buttonWidth - spacing
        );

        m_assetFilter.Draw("##AssetSearch", inputWidth);

        ImGui::SameLine();

        if (ImGui::Button("Import", ImVec2(buttonWidth, 0.0f)))
        {
            m_context.GetAssetManager().Build(m_assetFilter.InputBuf);
            
        }

        ImGui::Separator();
    }


































    static void BeginStyle(void)
    {
        // Panel background
        ImGui::PushStyleColor(
            ImGuiCol_WindowBg,
            ImVec4(0.20f, 0.21f, 0.23f, 1.0f));

        // Child window background
        ImGui::PushStyleColor(
            ImGuiCol_ChildBg,
            ImVec4(0.20f, 0.21f, 0.23f, 1.0f));

        // Default button
        ImGui::PushStyleColor(
            ImGuiCol_Button,
            ImVec4(0.20f, 0.21f, 0.23f, 1.0f));

        // Hovered button
        ImGui::PushStyleColor(
            ImGuiCol_ButtonHovered,
            ImVec4(0.33f, 0.34f, 0.37f, 1.0f));

        // Pressed button
        ImGui::PushStyleColor(
            ImGuiCol_ButtonActive,
            ImVec4(0.39f, 0.40f, 0.43f, 1.0f));

        // Layout
        ImGui::PushStyleVar(
            ImGuiStyleVar_FrameRounding, 5.0f);

        ImGui::PushStyleVar(
            ImGuiStyleVar_FramePadding, ImVec2(8.0f, 8.0f));

        ImGui::PushStyleVar(
            ImGuiStyleVar_ItemSpacing, ImVec2(12.0f, 8.0f));

        // button text style 
        ImGui::PushStyleVar(
            ImGuiStyleVar_ButtonTextAlign,
            ImVec2(0.5f, 1.0f)
        );
    }

    static void EndStyle(void)
    {
        ImGui::PopStyleColor(5);
        ImGui::PopStyleVar(4);
    }

}

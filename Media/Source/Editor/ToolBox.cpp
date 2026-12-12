#include "ToolBox.hpp"
#include <ImGui.hpp>
namespace MultiStation {

	ToolBox::ToolBox(IconRegistry& reg) noexcept : m_iconRegistry(reg) {
	} 
	void ToolBox::RegisterTool(const std::string& name) noexcept {
		auto it = m_tools.find(name);
		if (it != m_tools.end()) {
			// Tool with the same name already exists, handle the error as needed
			return;
		}

		m_tools[name].name = name;
	}

	void ToolBox::AddActionTool(const std::string& name, std::function<void(void)> action) noexcept{
		auto it = m_tools.find(name);
		if (it == m_tools.end()) {
			// Tool with the given name does not exist, handle the error as needed
			return;
		}

		it->second.actions.push_back( action);
	}

    void ToolBox::DrawTools(void) noexcept
    {
        for (auto& [name, tool] : m_tools)
        {
            ImGui::SameLine();

            if (ImGui::ImageButton(
                name.c_str(),
                m_iconRegistry.GetIcon(name),
                ImVec2(20.0f, 20.0f)))
            {
                for (auto& action : tool.actions)
                {
                    if (action)
                        action();
                }
            }

            if (ImGui::IsItemHovered())
            {
                ImGui::SetTooltip("%s", name.c_str());
            }
        }
    }
}

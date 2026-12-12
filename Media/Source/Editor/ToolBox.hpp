#pragma once
#include <Platform.hpp>
#include <functional>
#include <vector>
#include "IconRegistry.hpp"
#include <unordered_map>
namespace MultiStation {

	struct ToolBoxItem {
		std::string name;
		std::vector<std::function<void(void)>> actions;
	};

	class ToolBox {

	public:

		ToolBox(IconRegistry& reg) noexcept;

		/**
		 * @brief Registers a new tool with the given name.
		 * @param name The name of the tool to register.
		 */
		void RegisterTool(const std::string& name) noexcept;

		/**
		 * @brief Adds an action to the tool with the given name.
		 * @param name The name of the tool to add the action to.
		 * @param action The action to add to the tool.
		 */
		void AddActionTool(const std::string& name, std::function<void(void)> action) noexcept;

		/**
		 * @brief Executes all actions of all registered tools.
		 */
		void DrawTools(void) noexcept;



	private:
		std::unordered_map<std::string, ToolBoxItem> m_tools;
		IconRegistry& m_iconRegistry;
	};

}

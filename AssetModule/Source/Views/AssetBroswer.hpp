#pragma once
#include <ImGui.hpp>
#include <string>
#include <ECS.hpp>
#include <functional>
namespace MultiStation {

	class AssetBroswer : public IDrawable{

	public:

		AssetBroswer(EngineContext& context) noexcept;

		void SetSelectAssetCallback(std::function<void(UUID&)> callback) noexcept;

		// returns true on double click 
		bool DrawElement(const std::string& name, const ImTextureID& icon) noexcept;

		void Draw(void) noexcept;

		void DrawToolBox(void) noexcept;
	private: 
		std::function<void(UUID&)> m_selectedAssetCallback;
		EngineContext& m_context;
		ImGuiTextFilter m_assetFilter;
	};

}

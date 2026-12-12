#include "AssetInspector.hpp"
#include <ImGui.hpp>
namespace MultiStation {

	AssetInspector::AssetInspector(EngineContext& ctx) noexcept : m_ctx(ctx) {}

	void AssetInspector::Draw(void) noexcept {

		ImGui::Begin("Asset Viewer");

		if (!m_inspects) {
			ImGui::End();
			return;
		}
		
		ObjID runtimeID;
		if (!m_ctx.GetAssetManager().GetAssetRuntimeID(m_inspectedAsset, runtimeID)) {
			ImGui::End();
			return;
		}

		IInspectable* inspectable = Editor::GetInspectable(runtimeID);
		if (!inspectable) {
			ImGui::End();
			return;
		}

		Resource resource = m_ctx.GetAssetManager().Get(m_inspectedAsset);
		if (!resource.Get())
		{
			ImGui::End();
			return;
		}

		inspectable->DrawElement(resource.Get());

		ImGui::End();

	}

	void AssetInspector::InspectAsset(UUID asset) noexcept{
		m_inspectedAsset = asset;
		m_inspects = true;
	}

	void AssetInspector::DisableInspection(void) noexcept{
		m_inspects = false;
	}

}

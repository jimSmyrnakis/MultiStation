#include "AssetSystem.hpp"

namespace MultiStation {

	AssetSystem::AssetSystem(EngineContext& context) noexcept : m_context(context) {}

	void AssetSystem::OnAttach(void) noexcept {
		MS_ENGINE_INFO("Asset System OnAttach called !");

		// load all assets ahead of time as first implementation
		AssetRepository& repo = m_context.GetAssetManager().GetRepo();

		auto assets = repo.FindAllAssets();

		for (UUID asset : assets) {
			m_context.GetAssetManager().Load(asset);

		}


	};




	void AssetSystem::OnDettach(void) noexcept {
		MS_ENGINE_INFO("Asset System OnDettach called !");

		// save back all assets at the end

		AssetRepository& repo = m_context.GetAssetManager().GetRepo();

		auto assets = repo.FindAllAssets();

		for (UUID asset : assets) {
			if (m_context.GetAssetManager().HasAsset(asset))
				m_context.GetAssetManager().Save(asset);

		}

	};


}

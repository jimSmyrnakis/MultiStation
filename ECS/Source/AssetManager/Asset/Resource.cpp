#include "Resource.hpp"
#include "../Storage/AssetStorage.hpp"
namespace MultiStation {


	Resource::Resource(UUID& asset, AssetStorage& block) noexcept
		: m_asset(asset), m_storage(block) {

	}



	Asset* Resource::Get(void) noexcept {
		
		return m_storage.Get(m_asset);
	}


	const Asset* Resource::Get(void) const noexcept {
		return m_storage.Get(m_asset);
	}


	bool Resource::IsLoaded(void) const noexcept {
		return m_storage.HasAsset(m_asset);
	}



	UUID Resource::GetUUID(void) noexcept {
		return m_asset;
	}


}

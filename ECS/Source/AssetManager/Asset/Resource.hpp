#pragma once
#include "Asset.hpp"
#include <type_traits>
#include "../Storage/AssetStorage.hpp"
namespace MultiStation {

	struct AssetBlock;
	class Resource {
		

	public:

		Resource(UUID& asset, AssetStorage& storage ) noexcept;


		

		template<typename T>
		T* Get(void) noexcept;

		template<typename T>
		const T* Get(void) noexcept;


		bool IsLoaded(void) const noexcept;
		 
		Asset* Get(void) noexcept;

		const Asset* Get(void) const noexcept;

		UUID GetUUID(void) noexcept;

	private:
		UUID m_asset;
		AssetStorage& m_storage;
	};


	
	template<typename T>
	T* Resource::Get(void) noexcept {
		if constexpr (std::is_base_of_v<Asset, T>) {
			Asset* asset = Get();
			if (T::StaticTypeName() != asset->StaticTypeName()) {
				return nullptr;
			}
			return (T*)asset;
		}
		else {
			return nullptr;
		}
		return nullptr;
	}

	template<typename T>
	const T* Resource::Get(void) noexcept {
		if constexpr (std::is_base_of_v<Asset, T>) {
			const Asset* asset = Get();
			if (T::StaticTypeName() != asset->StaticTypeName()) {
				return nullptr;
			}
			return (T*)asset;
		}
		else {
			return nullptr;
		}
		return nullptr;
	}



}

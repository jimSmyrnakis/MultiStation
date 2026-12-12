#pragma once
#include "Asset.hpp"
#include <unordered_map>
#include <functional>
#include <memory>




namespace MultiStation {

	class AssetTypeRegistry {

	public:

		template<typename T>
		void Register(void) noexcept;


		template<typename T>
		bool HasRegister(void) noexcept;

		bool HasRegister(const std::string& type) noexcept;

		bool GetRuntimeID(const std::string& type , ObjID& id) noexcept;

		template<typename T>
		std::string GetRegisterType(void) noexcept;

		Asset* CreateAsset(const std::string& type) noexcept;

		template<typename T>
		Asset* CreateAsset(void) noexcept;


	private:
		std::unordered_map<
			std::string, 
			std::function<Asset*(void)>
		> m_typeRegistry;

		std::unordered_map<
			std::string,
			ObjID > m_runtimeIDs;
	};







	template<typename T>
	void AssetTypeRegistry::Register(void) noexcept {
		if constexpr (std::is_base_of_v<Asset, T>) {
			if (HasRegister<T>()) {
				return; // nothing
			}

			// if not registered
			// register it
			m_typeRegistry[GetRegisterType<T>()] = [this]() -> Asset* {
				Asset* asset = (Asset*) new T;
				asset->type = GetRegisterType<T>();
				return asset;
				};

			m_runtimeIDs[GetRegisterType<T>()] = GetObjectID<T>();
		}
		else {
			return; // not inherit from imetadata type
		}

	}


	template<typename T>
	bool AssetTypeRegistry::HasRegister(void) noexcept{
		if constexpr (std::is_base_of_v<Asset, T>) {
			
			return m_typeRegistry.count(GetRegisterType<T>()) != 0;
		}
		else {
			return false;
		}
		
	}

	template<typename T>
	std::string AssetTypeRegistry::GetRegisterType(void) noexcept {

		return T::StaticTypeName();
	}

	template<typename T>
	Asset* AssetTypeRegistry::CreateAsset(void) noexcept {
		return CreateAsset(GetRegisterType<T>());
	}

}

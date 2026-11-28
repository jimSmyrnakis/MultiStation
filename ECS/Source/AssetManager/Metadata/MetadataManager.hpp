#pragma once
#include "IMetadata.hpp"
#include "../../Serialization/Manager/SerializeManager.hpp"
#include <unordered_map>
#include <functional>
namespace MultiStation {

	class MetadataManager {

	public:

		MetadataManager(SerializeManager& smanager) noexcept;

		template<typename T>
		void Register(void) noexcept;

		template<typename T>
		bool HasRegister(void) const noexcept;

		bool HasRegister(const std::string& type) const noexcept;

		std::shared_ptr<IMetadata> Create(
			const std::string& type
		) noexcept;

		bool Load(
			const std::string& path , 
			std::shared_ptr<IMetadata>& metadata
		) noexcept;

		bool Save(
			const std::string& path , 
			std::shared_ptr<IMetadata>& metadata
		) noexcept;




	private:
		std::unordered_map<std::string, std::function<std::shared_ptr<IMetadata>(void)>> m_allocators;
		SerializeManager& m_smanager;
	};




	template<typename T>
	void MetadataManager::Register(void) noexcept {
		
		if constexpr (std::is_base_of_v<IMetadata, T>) {
			if (HasRegister<T>()) {
				return; // nothing
			}

			// if not registered
			// register it
			m_allocators[T::GetType()] = []() -> std::shared_ptr<IMetadata> {
				return std::make_shared<T>();
			};

			
		}
		else {
			return; // not inherit from imetadata type
		}


		


	}

	template<typename T>
	bool MetadataManager::HasRegister(void) const noexcept{
		return m_allocators.count(T::GetType()) != 0;
	}

}

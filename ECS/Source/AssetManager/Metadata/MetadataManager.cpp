#include "MetadataManager.hpp"

namespace MultiStation {
	MetadataManager::MetadataManager(SerializeManager& smanager) noexcept : m_smanager(smanager) {
		smanager.RegisterObject<IMetadataSerializer>(&IMetadataSerializer::GetInstance());
	}
	bool MetadataManager::Load(
		const std::string& path,
		std::shared_ptr<IMetadata>& metadata
	) noexcept {
		if (metadata == nullptr) {
			return false;
		}

		return m_smanager.LoadObject(GetObjectID<IMetadataSerializer>(), metadata.get(), path)
			== ErrorCode::SUCCESS;
	}

	bool MetadataManager::Save(
		const std::string& path,
		std::shared_ptr<IMetadata>& metadata
	) noexcept {
		if (metadata == nullptr) {
			return false;
		}

		return m_smanager.SaveObject(GetObjectID<IMetadataSerializer>(), metadata.get(), path)
			== ErrorCode::SUCCESS;
	}

	std::shared_ptr<IMetadata> MetadataManager::Create(
		const std::string& type
	) noexcept {
		if (m_allocators.count(type) == 0) {
			return nullptr;
		}

		return m_allocators[type]();
	}


	bool MetadataManager::HasRegister(const std::string& type) const noexcept {
		return m_allocators.count(type) != 0;
	}

}

#include "AssetManager.hpp"

namespace MultiStation {

	AssetManager::AssetManager(
		SerializeManager& smanager,
		AssetRepository& repo
	) noexcept
		:  m_smanager(smanager) , m_repository(repo) {

		m_metadataManager =
			std::make_unique<MetadataManager>(m_smanager);
		m_typeReg =
			std::make_unique<AssetTypeRegistry>();
		m_storage =
			std::make_unique<AssetStorage>(
				m_repository, *m_metadataManager, *m_typeReg);
		m_acp = std::make_unique<ACP>(m_repository, m_smanager, *m_metadataManager, *m_storage);
	}

	ErrorCode AssetManager::Build(const std::string& path) noexcept{
		return m_acp->Build(path);
	}


	bool AssetManager::GetAssetRuntimeID(UUID uuid, ObjID& id) noexcept {
		if (!HasAsset(uuid))
			return false;

		Asset* asst = m_storage->Get(uuid);
		if (!asst)
			return false;

		return m_typeReg->GetRuntimeID(asst->GetType(), id);
	}





	bool AssetManager::Create(
		const std::string& type, UUID& uuid 
	) noexcept {
		return m_storage->Create(type, uuid);
	}


	ErrorCode AssetManager::Load(
		UUID asset_uuid
	) noexcept{
		return m_storage->Load(asset_uuid);
	}


	ErrorCode AssetManager::Unload(UUID asset_uuid) noexcept{
		return m_storage->Unload(asset_uuid);
	}


	Resource AssetManager::Get(UUID uuid) noexcept{
		Resource resource(uuid, *m_storage);
		return resource;
	}

	const Resource AssetManager::Get(UUID uuid) const noexcept{
		const Resource resource(uuid, *m_storage);
		return resource;
	}

	AssetRepository& AssetManager::GetRepo(void) noexcept {
		return m_repository;
	}

	ErrorCode AssetManager::Save(
		UUID uuid,
		const std::string& parent_path ,
		const std::string& file_ext 
	) noexcept{
		return m_storage->Save(uuid , parent_path , file_ext);
	}

	bool AssetManager::HasAsset(UUID uuid) noexcept{
		return m_storage->HasAsset(uuid);
	}

}

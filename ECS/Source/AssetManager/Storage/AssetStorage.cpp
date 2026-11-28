#include "AssetStorage.hpp"
#include <IO.hpp>
namespace MultiStation {

	AssetStorage::AssetStorage(
		AssetRepository& repo,
		MetadataManager& metMan,
		AssetTypeRegistry& typeReg
	) noexcept : m_repo(repo), m_metaManager(metMan), m_typeRegistry(typeReg) {

	}

	bool AssetStorage::Create(
		const std::string& type, UUID& uuid 
	) noexcept {

		auto it = m_assets.find(uuid);
		if (it != m_assets.end()) {
			return true;
		}
		
		Asset* asset = (m_typeRegistry.CreateAsset(type));
		if (!asset)
			return false;

		asset->SetUUID(uuid);
		m_assets[uuid] = asset;

		asset->Initialize();
		
		return true;
	}

	ErrorCode AssetStorage::Save(
		UUID uuid,
		const std::string& parent_path ,
		const std::string& file_ext 
	) noexcept {
		AssetRecord record;
		bool res;
		ErrorCode err;
		if (!HasAsset(uuid))
			return ErrorCode::NOT_EXISTS;
		Asset* asset = m_assets[uuid];
		if (!asset)
			return ErrorCode::OPERATION_FAILED;
		std::shared_ptr<IMetadata> metadata = asset->GetMetadata();
		bool has_metadata = asset->GetMetadata() && m_metaManager.HasRegister(asset->GetMetadataType());

		// is it recorded ?
		res = m_repo.FindAssetBy(uuid , record);

		if (res) {
			// if is already recorded 
			// use record for saving 
			// save metadata if has any
			res = m_metaManager.HasRegister(asset->GetMetadataType()) && metadata;
			if (res) {
				m_metaManager.Save(record.metadata_path, metadata);
			}
			
			err = asset->Save(record.path);
			if (err != ErrorCode::SUCCESS) {
				return err;
			}

		}
		else {
			// if is not already recorded , then is created for first time
			IO::FileInfo info;
			int parent_handle;
			
			// 1. parent path must be a folder and extension be at least 3 chars
			err = IO::Info(parent_path, info);
			if (err != ErrorCode::SUCCESS)
				return err;
			if (info.type != IO::FileType::DIR || file_ext.length() < 3) {
				return ErrorCode::BAD_PARAMS;
			}
			// 2. We must be able to create the files for asset and metadata
			std::string asset_path = parent_path + "\\" + asset->GetType() + std::to_string(uuid) + "." + file_ext;
			std::string meta_path = parent_path + "\\" + asset->GetType() + std::to_string(uuid) + "." + "meta";
			err = IO::Create(asset_path , false);
			if (err != ErrorCode::SUCCESS)
				return err;
			if (has_metadata) {
				err = IO::Create(meta_path, false);
				if (err != ErrorCode::SUCCESS)
					return err;
			}
			// 3. Save metadata if exist's
			if (has_metadata) {
				m_metaManager.Save(meta_path, metadata);
			}
			// 4. Save Asset
			err = asset->Save(asset_path);
			if (err != ErrorCode::SUCCESS)
				return err;
			// 5. Save record
			AssetRecord record;
			record.access_state = AccessState::EDITABLE;
			record.path = asset_path;
			record.type = asset->GetType();
			record.uuid = uuid;
			record.metadata_path = has_metadata ? meta_path : "";
			m_repo.CreateAsset(record);
		}




		return ErrorCode::SUCCESS;
	}


	ErrorCode AssetStorage::Load(
		UUID uuid
	) noexcept {
		// Search if asset is loaded
		auto it = m_assets.find(uuid);
		if (it != m_assets.end()) {
			return ErrorCode::SUCCESS;
		}

		// If not LOAD FROM THE FILE 
		AssetRecord asset_record;
		bool res;
		ErrorCode err;

		res = m_repo.FindAssetBy(uuid , asset_record);
		if (!res) {
			// there is no asset recorded like it 
			return ErrorCode::NOT_EXISTS;
		}

		// Asset found use record to retreive info 


		
		// 1. Create emtpy asset first
		Asset* asset = m_typeRegistry.CreateAsset(asset_record.type);
		if (!asset) {
			return ErrorCode::MEMORY_ALLOC_FAILED;
		}
		asset->SetUUID(uuid);
		// 2. Load metadata if has any 
		res = m_metaManager.HasRegister(asset->GetMetadataType()) ;
		if (res) {
			std::shared_ptr<IMetadata> metadata = m_metaManager.Create(asset->GetMetadataType());
			res = m_metaManager.Load(asset_record.metadata_path, metadata);
			if (!res) {
				return ErrorCode::OPERATION_FAILED;
			}
			asset->SetMetadata(metadata);
		}
		// 3. Load Asset 
		err = asset->Load(asset_record.path);
		if (err != ErrorCode::SUCCESS) {
			return err;
		}
		// 4. Record asset
		m_assets[uuid] = asset;
		// 5. Initialize Asset
		asset->Initialize();
		return ErrorCode::SUCCESS;
	}


	ErrorCode AssetStorage::Unload(UUID uuid) noexcept {
		auto it = m_assets.find(uuid);
		if (it == m_assets.end()) {
			return ErrorCode::NOT_EXISTS;
		}

		it->second->Finilize();
		delete it->second;
		m_assets.erase(uuid);

		return ErrorCode::SUCCESS;
	}





	Asset* AssetStorage::Get(UUID uuid) noexcept{
		auto it = m_assets.find(uuid);
		if (it == m_assets.end()) {
			return nullptr;
		}
		return it->second;
	}

	const Asset* AssetStorage::Get(UUID uuid) const noexcept {
		auto it = m_assets.find(uuid);
		if (it == m_assets.end()) {
			return nullptr;
		}
		return it->second;
	}


	bool AssetStorage::HasAsset(UUID uuid) noexcept {
		auto it = m_assets.find(uuid);
		if (it == m_assets.end()) {
			return false;
		}
		return true;
	}

}

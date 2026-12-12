#include "AssetRepository.hpp"

namespace MultiStation{
	AssetRepository::AssetRepository(
		SerializeManager& manager,
		const std::string& path
	) noexcept : m_db(manager){
		m_path = path;
		AssetRepoSerializer& serializer = AssetRepoSerializer::GetInstance();
		m_db.RegisterObject(GetObjectID<AssetRepository>(), &serializer);
		Load();
	}

	AssetRepository::~AssetRepository(void) noexcept{

	}




	// Search methods

	AssetRepository::AssetUUIDView AssetRepository::FindAllAssets(void) const noexcept {
		return std::views::keys(m_assets);
	}



	bool AssetRepository::FindAssetBy(UUID uuid,AssetRecord& out) const noexcept{
		auto it = m_assets.find(uuid);
		if (it == m_assets.end()) {
			return false;
		}

		out = it->second;

		return true;
	}

	AssetRepository::SourceUUIDView AssetRepository::FindAllSources(void) const noexcept {
		return std::views::keys(m_sources);
	}

	bool AssetRepository::FindSourceBy(UUID uuid,SourceRecord& out) const noexcept{
		auto it = m_sources.find(uuid);
		if (it == m_sources.end()) {
			return false;
		}

		out = it->second;

		return true;
	}

	bool AssetRepository::FindSourceAssetsBy(UUID source_uuid,std::vector<SourceAssetRecord>& out) const noexcept{
		auto it = m_sourceAssets.find(source_uuid);
		if (it == m_sourceAssets.end()) {
			return false;
		}

		out = it->second;

		return true;
	}

	bool AssetRepository::FindAssetUUIDBy(UUID source_uuid, const std::string& key,UUID& out) const noexcept{
		auto it = m_sourceAssets.find(source_uuid);
		if (it == m_sourceAssets.end()) {
			return false;
		}
		auto& source_assets = it->second;
		for (const SourceAssetRecord& record : source_assets) {
			if ((record.source_uuid == source_uuid) && (record.key == key)) {
				out = record.asset_uuid;
				return true;
			}
		}

		return false;
	}

	bool AssetRepository::FindSourceAssetKeyBy(UUID source_id, UUID asset_uuid,std::string& out) const noexcept{
		auto it = m_sourceAssets.find(source_id);
		if (it == m_sourceAssets.end()) {
			return false;
		}
		auto& source_assets = it->second;
		for (const SourceAssetRecord& record : source_assets) {
			if ((record.source_uuid == source_id) && (record.asset_uuid == asset_uuid)) {
				out = record.key;
				return true;
			}
		}

		return false;
	}

	bool AssetRepository::FindSourceByPath(const std::string& path, SourceRecord& out) const noexcept {

		for (auto it = m_sources.begin(); it != m_sources.end(); it++) {
			if (it->second.path == path) {
				out = it->second;
				return true;
			}
		}

		return false;
	}


	// Add methods
	bool AssetRepository::CreateAsset(const AssetRecord& record) noexcept{
		auto it = m_assets.find(record.uuid);
		if (it != m_assets.end()) {
			return false;
		}
		m_assets[record.uuid] = record;
		return true;
	}

	bool AssetRepository::CreateSource(const SourceRecord& record) noexcept{
		auto it = m_sources.find(record.uuid);
		if (it != m_sources.end()) {
			return false;
		}
		m_sources[record.uuid] = record;
		return true;
	}

	bool AssetRepository::CreateSourceAsset(const SourceAssetRecord& record) noexcept{
		
		if (m_assets.count(record.asset_uuid) == 0)
			return false;

		if (m_sources.count(record.source_uuid) == 0)
			return false;

		auto& vec = m_sourceAssets[record.source_uuid];

		for (const auto& saRec : vec) {
			if (saRec.key == record.key ||
				saRec.asset_uuid == record.asset_uuid)
				return false;
		}

		vec.push_back(record);
		return true;
	}

	// Remove methods
	bool AssetRepository::DeleteAsset(UUID uuid) noexcept{
		auto it = m_assets.find(uuid);
		if (it == m_assets.end()) {
			return false;
		}
		m_assets.erase(it);

		// erase group record from sources assets relation array
		for (auto& group : m_sourceAssets) {
			auto it = group.second.begin();
			for (;it != group.second.end(); it++) {
				if (it->asset_uuid == uuid) {
					group.second.erase(it);
					break;
				}
			}
		}
		return true;
	}

	bool AssetRepository::DeleteSource(UUID uuid) noexcept{
		


		auto it = m_sources.find(uuid);
		if (it == m_sources.end()) {
			return false;
		}
		// erase from source
		m_sources.erase(it);
		// erase from source asset related records too
		m_sourceAssets.erase(uuid);
		
		return true;
	}

	bool AssetRepository::DeleteSourceAsset(UUID source_uuid, const std::string& key) noexcept{
		auto it = m_sourceAssets.find(source_uuid);
		if (it == m_sourceAssets.end()) {
			return false;
		}

		std::vector<SourceAssetRecord>& vec = it->second;
		for (int i = 0; i < vec.size(); i++) {
			if (vec[i].key == key) {
				vec.erase(vec.begin() + i);
				return true;
			}
		}
		
		return false;
	}

	// updates 

	bool AssetRepository::UpdateAsset(UUID uuid, const AssetRecord& asset) noexcept {
		auto it = m_assets.find(uuid);
		if (it == m_assets.end()) {
			return false;
		}
		m_assets[uuid] = asset;
		// left the uuid untached 
		m_assets[uuid].uuid = uuid;
		return true;
	}

	bool AssetRepository::UpdateSource(UUID uuid, const SourceRecord& source) noexcept{
		auto it = m_sources.find(uuid);
		if (it == m_sources.end()) {
			return false;
		}
		m_sources[uuid] = source;
		// left the uuid untached
		m_sources[uuid].uuid = uuid;
		return true;
	}

	bool AssetRepository::UpdateSourceAsset(
		UUID source_uuid,
		const std::string& key,
		UUID asset_uuid
	) noexcept {
		// search asset uuid of record
		if (m_assets.count(asset_uuid) == 0)
			return false;
		// search source group 
		auto it = m_sourceAssets.find(source_uuid);
		if (it == m_sourceAssets.end())
			return false;

		auto& vec = it->second;
		// search for one with similar asset uuid in the group 
		for (const auto& rec : vec) {
			if (rec.key != key &&
				rec.asset_uuid == asset_uuid)
				return false;
		}
		// if not find and update the current one
		for (auto& rec : vec) {
			if (rec.key == key) {
				rec.asset_uuid = asset_uuid;
				return true;
			}
		}
		// if not found in group
		return false;
	}



	// Extra moethods


	

	void AssetRepository::Flush(void) noexcept {
		m_db.SaveObject(GetObjectID<AssetRepository>(), this, m_path);
	}

	bool AssetRepository::Load(void) noexcept {
		return m_db.LoadObject(GetObjectID<AssetRepository>(), this, m_path) == ErrorCode::SUCCESS;
	}
}

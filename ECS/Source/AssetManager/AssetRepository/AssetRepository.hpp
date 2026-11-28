#pragma once
#include "../Records/AssetRecord.hpp"
#include "../Records/SourceRecord.hpp"
#include "../Records/SourceAssetRecord.hpp"
#include "../../Serialization/IArchive.hpp"
#include "../../Serialization/Manager/SerializeManager.hpp"
#include <vector>
#include <unordered_map>
namespace MultiStation {

	class AssetRepoSerializer : public ISerialize {


	private:

		/**
		 * @brief Constructs an AssetRepoSerializer object.
		 */
		AssetRepoSerializer(void) noexcept = default;

		/**
		 * @brief Destroys the AssetRepoSerializer object.
		 */
		virtual ~AssetRepoSerializer(void) noexcept = default;

	public:

		bool Serialize(void* ref, IArchiveWriter* archive) override;

		bool Deserialize(void* ref, IArchiveReader* archive) override;


		static AssetRepoSerializer& GetInstance(void) noexcept;
	};

	class AssetRepository {

	public:

		AssetRepository( 
			SerializeManager& manager,
			const std::string& path
		) noexcept;

		~AssetRepository(void) noexcept;


		void Flush(void) noexcept;

		// Create methods
		bool CreateAsset(const AssetRecord& record) noexcept;

		bool CreateSource(const SourceRecord& record) noexcept;

		bool CreateSourceAsset(const SourceAssetRecord& record) noexcept;

		// Read methods
		bool FindAssetBy(UUID uuid,AssetRecord& out) const noexcept;

		bool FindSourceBy(UUID uuid,SourceRecord& out) const noexcept;

		bool FindSourceAssetsBy(UUID source_uuid,std::vector<SourceAssetRecord>& out) const noexcept;

		bool FindAssetUUIDBy(UUID source_uuid, const std::string& key,UUID& out) const noexcept;
		
		bool FindSourceAssetKeyBy(UUID source_id , UUID asset_uuid,std::string& out) const noexcept;

		bool FindSourceByPath(const std::string& path, SourceRecord& out) const noexcept;

		// Update methods

		bool UpdateAsset(UUID uuid, const AssetRecord& asset) noexcept;

		bool UpdateSource(UUID uuid, const SourceRecord& source) noexcept;

		bool UpdateSourceAsset(UUID source_uuid, const std::string& key, UUID asset_uuid) noexcept;


		// Delete methods
		bool DeleteAsset(UUID uuid) noexcept;

		bool DeleteSource(UUID uuid) noexcept;

		bool DeleteSourceAsset(UUID source_uuid, const std::string& key) noexcept;


		


		// Extra moethods

	private:
		friend class AssetRepoSerializer;

		virtual bool Serialize(IArchiveWriter& writer) noexcept;

		virtual bool Deserialize(IArchiveReader& reader) noexcept;


	private:
		bool Load(void) noexcept;

	private:
		std::unordered_map<UUID, AssetRecord> m_assets;
		std::unordered_map<UUID, SourceRecord> m_sources;
		std::unordered_map<UUID, std::vector<SourceAssetRecord>> m_sourceAssets;
		SerializeManager& m_db;
		std::string m_path;
	};


	

}


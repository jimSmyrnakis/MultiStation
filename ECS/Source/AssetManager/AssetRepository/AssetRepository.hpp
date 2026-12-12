#pragma once
#include "../Records/AssetRecord.hpp"
#include "../Records/SourceRecord.hpp"
#include "../Records/SourceAssetRecord.hpp"
#include "../../Serialization/IArchive.hpp"
#include "../../Serialization/Manager/SerializeManager.hpp"
#include <vector>
#include <unordered_map>
#include <ranges>
/**
 * @file AssetRepository.hpp 
 * @brief Contains the Asset repository class
 * @version 0.1
 */
namespace MultiStation {

	/**
	 * @class AssetRepoSerializer
	 * @brief The asset repository serializer implementation for serialization and desirialization 
	 * of the asset repo when we save it . 
	 */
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

		/**
		 * @brief Serializes / Saves the asset repository given by ref . 
		 * @param ref The address to a AssetRepository object
		 * @param archive The archive to write on 
		 * @return True on success , false otherwise .
		 */
		bool Serialize(void* ref, IArchiveWriter* archive) override;
		/**
		 * @brief Deserializes / Loads the asset repository to the given ref .
		 * @param ref The address to a AssetRepository object
		 * @param archive The archive to read from
		 * @return True on success , false otherwise .
		 */
		bool Deserialize(void* ref, IArchiveReader* archive) override;

		/**
		 * @returns Returns the serialization object singleton that the 
		 * serialize manager has to call for the serialization . 
		 */
		static AssetRepoSerializer& GetInstance(void) noexcept;
	};

	/**
	 * @class AssetRepository
	 * @brief Responsible for handling the assets of the engine project 
	 * , relations to original sources and other info like what type of 
	 * asset we have , uuids etc. Fethermore is responsible for accessing 
	 * either the database/file and update it's content's .
	 */
	class AssetRepository {
	public:
		using AssetMap = std::unordered_map<UUID, AssetRecord>;
		using AssetUUIDView =
			std::ranges::keys_view<std::ranges::ref_view<const AssetMap>>;

		using SourceMap = std::unordered_map<UUID, SourceRecord>;
		using SourceUUIDView =
			std::ranges::keys_view<std::ranges::ref_view<const SourceMap>>;
	public:

		AssetRepository( 
			SerializeManager& manager,
			const std::string& path
		) noexcept;

		~AssetRepository(void) noexcept;

		/**
		 * @brief most of the methods store temporary the new records , so the Flush
		 * saves them all back to the file / database .  
		 */
		void Flush(void) noexcept;

		// Create methods
		/**
		 * @brief Creates a new asset record for this repository .
		 * Asset record should not have other uuid matches it  
		 * @param record The new asset record
		 * @return True if creation succesfully or false if there is other uuid match 
		 * record . 
		 */
		bool CreateAsset(const AssetRecord& record) noexcept;

		bool CreateSource(const SourceRecord& record) noexcept;

		bool CreateSourceAsset(const SourceAssetRecord& record) noexcept;

		// Read methods
		

		AssetUUIDView FindAllAssets(void) const noexcept;

		bool FindAssetBy(UUID uuid,AssetRecord& out) const noexcept;

		SourceUUIDView FindAllSources(void) const noexcept;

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


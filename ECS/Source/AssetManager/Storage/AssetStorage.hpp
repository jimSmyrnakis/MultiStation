#pragma once
#include "../Asset/Asset.hpp"
#include "../Asset/TypeRegistry.hpp"
#include "../AssetRepository/AssetRepository.hpp"
#include "../Metadata/MetadataManager.hpp"
#include <Utilities.hpp>
#include <unordered_map>
#include <atomic>
namespace MultiStation {

	struct AssetBlock {
		Asset* ptr = nullptr;
		std::atomic<uint32_t> ref_counter = 0;
	};

	class AssetStorage {

	public:

		AssetStorage(
			AssetRepository& repo,
			MetadataManager& metMan,
			AssetTypeRegistry& typeReg
		) noexcept ;


		
		template<typename T>
		bool Create(UUID& uuid) noexcept;

		/**
		 * @brief Creates in storage the newly requested asset . This asset is not represented yet to
		 * the project as existing asset , for that use save after this operation .
		 * @param type The type of asset from what is recorded .
		 * @param uuid The Global ID of the asset we want
		 * @return False if couldn't created or true if is already created or created 
		 * for the first time 
		 */
		bool Create(
			const std::string& type, UUID& uuid
		) noexcept;

		/**
		 * @brief Creates and loads an asset from the project repo based on it's uuid as well 
		 * initialize it . 
		 * @note This is a simple implementation as each asset may or may not need other assets 
		 * to be loaded first . This version will come later .
		 * @param asset_uuid The asset project uuid of it 
		 * @return SUCCESS on either succesfully loading the asset or when the asset already exist's
		 * , otherwise something else .  
		 */
		ErrorCode Load(
			UUID asset_uuid 
		) noexcept;

		/**
		 * @brief Removes the asset from the storage after first finilize it . 
		 * @param asset_uuid The asset uuid we want to remove .
		 * @returns SUCCESS on unload sucessfull operation or NOT EXISTS if is not found . 
		 */
		ErrorCode Unload(UUID asset_uuid) noexcept;

		/**
		 * @param uuid The guid of the asset to retreive from this storage
		 * @return The asset pointer if exist's or nullptr
		 */
		Asset* Get(UUID uuid) noexcept;
		/**
		 * @param uuid The guid of the asset to retreive from this storage
		 * @return The asset pointer if exist's or nullptr
		 */
		const Asset* Get(UUID uuid) const noexcept;

		/**
		 * @brief  Saves an existing asset on the storage to disk , if asset is already exist's 
		 * on the project it saves it there , if is new asset it uses parent path and file extension
		 * to save back the metadata and asset . 
		 * @param uuid The asset guid
		 * @param parent_path The parent folder to save the asset if is new created one
		 * @param file_ext The file extension of the asset file used to create the file of the new asset
		 * @returns SUCCESS on saving without errors , or bad params if parent is not folder or ext is less 
		 * than 3 chars on new created asset , IO::CREATE response if files couldn't created , or NOT EXISTS
		 * if asset not found , or asset save response if failed . 
		 */
		ErrorCode Save(
			UUID uuid , 
			const std::string& parent_path ="", 
			const std::string& file_ext =""
		) noexcept;

		/**
		 * @param uuid The asset guid
		 * @returns True if storage has an existing one , false otherwise 
		 */
		bool HasAsset(UUID uuid) noexcept;
		


	private:
		AssetRepository& m_repo;
		MetadataManager& m_metaManager;
		AssetTypeRegistry& m_typeRegistry;
		DAG<UUID> m_assetsDependencies; // keeps at runtime the dependencies of assets
		std::unordered_map<
			UUID, 
			Asset*
		> m_assets;
	};


	template<typename T>
	bool AssetStorage::Create(UUID& uuid) noexcept {
		if (!m_typeRegistry.HasRegister<T>())
			return false;

		return Create(m_typeRegistry.GetRegisterType<T>() , uuid);
	}

}

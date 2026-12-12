#pragma once
#include "AssetRepository/AssetRepository.hpp"
#include "Storage/AssetStorage.hpp"
#include "Asset/TypeRegistry.hpp"
#include "ACP/ACP.hpp"
#include "Metadata/MetadataManager.hpp"
#include "Asset/Resource.hpp"
namespace MultiStation {

	class AssetManager {

	public:

		AssetManager(
			SerializeManager& smanager , 
			AssetRepository& repo
		) noexcept;

		/**
		 * @brief Builds assets from a given file if there is an exporter supporting this
		 * file extension
		 * @param filepath The file location
		 * @return SUCCESS on succesfully created assets etc.
		 */
		ErrorCode Build(const std::string& filepath) noexcept;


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
		Resource Get(UUID uuid) noexcept;
		/**
		 * @param uuid The guid of the asset to retreive from this storage
		 * @return The asset pointer if exist's or nullptr
		 */
		const Resource Get(UUID uuid) const noexcept;

		/**
		 * @brief Method returns the asset repo just for help right now
		 * 
		 */
		AssetRepository& GetRepo(void) noexcept;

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
			UUID uuid,
			const std::string& parent_path = "",
			const std::string& file_ext = ""
		) noexcept;

		/**
		 * @param uuid The asset guid
		 * @returns True if storage has an existing one , false otherwise
		 */
		bool HasAsset(UUID uuid) noexcept;

		bool GetAssetRuntimeID(UUID uuid , ObjID& id) noexcept;

		template<typename T>
		void RegisterAsset(void) noexcept;

		template<typename T>
		bool HasRegisterAsset(void) noexcept;

		template<typename T>
		void RegisterMetadata(void) noexcept;

		template<typename T>
		bool HasRegisterMetadata(void) noexcept;

		template<typename T>
		bool RegisterExporter(void) noexcept;

		template<typename T>
		bool RegisterCompiler(void) noexcept;

	private:
		std::unique_ptr<ACP> m_acp;
		std::unique_ptr<AssetStorage> m_storage;
		std::unique_ptr<MetadataManager> m_metadataManager;
		std::unique_ptr<AssetTypeRegistry> m_typeReg;
		AssetRepository& m_repository;
		SerializeManager& m_smanager;

	};














	template<typename T>
	void AssetManager::RegisterMetadata(void) noexcept {
		m_metadataManager->Register<T>();
	}

	template<typename T>
	bool AssetManager::HasRegisterMetadata(void) noexcept{
		return m_metadataManager->HasRegister<T>();
	}


	template<typename T>
	bool AssetManager::Create(UUID& uuid) noexcept {
		return m_storage->Create<T>(uuid);
	}

	template<typename T>
	void AssetManager::RegisterAsset(void) noexcept {
		return m_typeReg->Register<T>();
	}

	template<typename T>
	bool AssetManager::HasRegisterAsset(void) noexcept {
		return m_typeReg->HasRegister<T>();
	}

	template<typename T>
	bool AssetManager::RegisterExporter(void) noexcept {
		return m_acp->RegisterExporter<T>();
	}

	template<typename T>
	bool AssetManager::RegisterCompiler(void) noexcept {
		return m_acp->RegisterCompiler<T>();
	}

}

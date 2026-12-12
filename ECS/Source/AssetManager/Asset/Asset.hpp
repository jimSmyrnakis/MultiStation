#pragma once
#include <Platform.hpp>
#include "../Metadata/IMetadata.hpp"
#include <set>
/**
 * @author Dimitris Smyrnakis
 * @brief This file contains the definition of the Asset of the engine .
 * @version 0.1
 */
namespace MultiStation {
	class AssetTypeRegistry;
#define DECLARE_ASSET_TYPE(Type) \
    static const char* StaticTypeName() noexcept { return #Type; }
	/**
	 * @class Asset
	 * @brief Asset class is the base class for every Asset in the game engine 
	 * for examble a mesh asset should inherit from Asset and implement it's 
	 * virtual methods . Like load / save / init and fini be the most important . 
	 */
	class Asset {
	public:
		Asset(void) noexcept;
		/**
		 * @brief virtual destructor for the Asset class
		 */
		virtual ~Asset(void) noexcept = default;
		/**
		 * @brief Sets the UUID of the asset
		 * @param uuid The UUID to set for the asset
		 */
		void SetUUID(UUID uuid) noexcept;
		/**
		 * @returns The UUID of the asset
		 */
		UUID GetUUID(void) const noexcept;
		/**
		 * @brief Sets the metadata of the asset  .
		 * @param metadata The metadata reference .
		 */
		void SetMetadata(std::shared_ptr<IMetadata>& metadata) noexcept;
		/**
		 * @returns Metadata pointer , nullptr if there is no metadata  
		 */
		std::shared_ptr<IMetadata> GetMetadata(void) noexcept;
		/**
		 * @returns The metadata type that the asset supports , this should match with a 
		 * existing metadata otherwise they will be no metadata . 
		 */
		virtual std::string& GetMetadataType(void) noexcept = 0;
		/**
		 * @returns The type of the asset as a string (e.g., "Mesh", "Texture", etc.)
		 * @note It should not conflict with other asset types and should be unique for each asset type.
		 */
		const std::string& GetType(void) const noexcept ;
		/**
		 * @brief Loads an asset from a file .
		 * @param path File path to load the asset
		 * @returns SUCCESS on succesfully loading the file to memory.
		 */
		virtual ErrorCode Load(const std::string& path) noexcept = 0;
		/**
		 * @brief Saves the asset to a file . 
		 * @param path The file path to save the file
		 * @returns SUCCESS on succesfully saving the asset to the file.
		 */
		virtual ErrorCode Save(const std::string& path) noexcept = 0;
		/**
		 * @brief Called for the asset to initiallize (logging in or loading initialization )
		 * it self for usage in runtime engine state .  
		 * @returns SUCCESS on successfull initialization . 
		 */
		virtual ErrorCode Init(void) noexcept = 0;
		/**
		 * @brief Called for the asset to finilize it self , at unloading from engine this 
		 * called as a destructor of the asset .
		 * @returns SUCCESS on successfull finilization , on failure will just recorded . 
		 */
		virtual ErrorCode Fini(void) noexcept = 0;
		/**
		 * .
		 * 
		 * \return 
		 */
		virtual const std::set<UUID>& GetDependencies(void) const noexcept;

		ErrorCode Initialize(void) noexcept;

		ErrorCode Finilize(void) noexcept;

		bool IsInitialized(void) const noexcept;

		virtual const std::string& GetExt(void) const noexcept ;

		DECLARE_ASSET_TYPE(Asset);
	protected:
		UUID uuid{};
		std::shared_ptr<IMetadata> metadata = nullptr;
		std::string type = "";
		std::set<UUID> dependencies = {};
		std::string ext = "asset";
	private:
		friend class AssetTypeRegistry;
		bool m_isInit = false;

	};

}

#pragma once
#include <stdint.h>
#include <stddef.h>
#include <atomic>
#include <functional>
#include "../Serialization/IArchive.hpp"
#include <Platform.hpp>
namespace MultiStation{

	using CompID = uint64_t;
	using EntID = uint32_t;
	

	extern std::atomic<CompID> s_typeID ;

	extern EntID rootEntity;
	extern EntID nullEntity;
	
	
	/**
	 * @brief Gives for different types of components a unique id
	 * 
	 * \return  
	 */
	template<typename T>
	CompID GetComponentID(void) {
		static CompID id = ((uint64_t)1) <<
			s_typeID.fetch_add(
				1, 
				std::memory_order_relaxed
			);

		return id ;
	}

	

	using ModuleID = uint32_t;
	extern std::atomic <ModuleID> moduleIdGenerator;
	template<typename T>
	ModuleID GetModuleID(void) {
		static ModuleID newID = moduleIdGenerator.fetch_add(1, std::memory_order_relaxed);

		return newID;
	}

	class Scene;
	class SerializeManager;
	class AssetManager;
	struct EngineContext {

		/**
		 * @brief Returns the current scene that is loaded in the engine
		 */
		std::function<Scene* ()> GetCurrentScene;

		/**
		 * @brief Returns the serializer to register components and objects 
		 * for scene serialization.
		 */
		std::function<SerializeManager* ()> GetSerializer;


		/**
		 * @brief Creates a new empty scene and returns the id of this scene (Scene is set as background Scene)
		 *
		 * @return The new scene id or -1 if there is no other scenes can be created
		 */
		std::function<int(void) > CreateScene;

		/**
		 * @brief Loads a scene from contents of a file , if this scene has already things inside
		 * is possible to choose if they will removed first or not . By default the scene will be cleared first .
		 * @param sceneID The Scene ID
		 * @param clear_first If true the scene will be cleared first and then loaded otherwise it will be loaded on top of the existing scene
		 * @param sceneName The scene path
		 * @return A id of the scene or -1 if the scene path does not exist's .
		 * @note If the scene is the active one then it will still remain active but at the same time the
		 * new data will loaded as is running .
		 */
		std::function<bool (int sceneID, const std::string& sceneName, bool clear_first ) > LoadScene;

		/**
		 * @returns True if the scene with this id is loaded and false otherwise .
		 * @param SceneID The scene id
		 */
		std::function<bool(int SceneID) > IsSceneLoaded;

		/**
		 * @brief Saves the specified scene to a file (Based on Scene ID) .
		 * @param sceneID The Scene id
		 * @param sceneName The scene path to save the scene
		 * @return True if the scene (Scene ID) exists and path exist's
		 */
		std::function<bool(int sceneID, const std::string& sceneName) > SaveScene;

		/**
		 * @brief Deactivates the current scene and
		 * activates a pre loaded scene (background scene) based on the id making it the active scene .
		 * @param sceneID The Scene id
		 * @return True if the scene is background scene (not active) and ofcourse exists .
		 */
		std::function<bool (int sceneID) > ActivateScene;

		/**
		 * @brief Destroyes a scene based on the id . If The id is the active scene then the last load
		 * requested scene will be activated as the active scene or if there is no other scene then no scene
		 * will exists .
		 * @param sceneID The scene id
		 * @return True if the scene exists and destroyed otherwise false
		 */
		std::function<bool (int sceneID) > DestroyScene;

		/**
		 * @param sceneID The scene id
		 * \return True if scene exist's with this id , false otherwise
		 */
		std::function<bool (int sceneID) > HasScene;


		/**
		 * @returns The reference to the asset manager for assets operations
		 * and registrations .
		 */
		std::function<AssetManager& () > GetAssetManager;

	};

}

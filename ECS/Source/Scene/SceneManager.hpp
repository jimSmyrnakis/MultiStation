#pragma once
#include "Scene.hpp"
#include "SceneSerializer.hpp"
#include "../Serialization/Archive/TextArchive.hpp"
#include "../Serialization/Manager/SerializeManager.hpp"
#include "../Object/ObjectMap.hpp"
#include "../Globals/Globals.hpp"
#include <Platform.hpp>
#include <Utilities.hpp>
/**
 * @file SceneManager.hpp
 * @author Dimitris Smyrnakis
 * @brief Responsible for handling scenes , loading , saving and switching between them .
 * @version 0.1
 */
namespace MultiStation{

	/**
	 * @note Scenes are loaded / saved and activated after the logic update in a safe phase 
	 * , load/save methods give commands to scene manager . Fethermore scene loading may or may not 
	 * be synchronous io , meaning that it can take multiple cycles to load a big one scene or to save 
	 * one or even multiple ones . 
	 */
	class SceneManager {

	private:
		enum CMDType {
			CREATE		,	 
			DESTROY		,
			LOAD		,
			SAVE		,
			ACTIVATE	,
			DEACTIVATE	,
			CLEAR_ALL	
		};

		struct command {
			CMDType type;
			int sceneID;
			bool clear_first;
			std::string path;
		};

	public:
		
		SceneManager(
			EngineContext&			ctx			,
			ObjectMap&				objMap		, 
			SerializeManager&		manager		,
			SystemManager&			sysMan		,
			IArchiveReader&			reader		,
			IArchiveWriter&			writer
		) noexcept ;

		~SceneManager(void) noexcept;
		/**
		 * @brief Initialize the Scene Manager 
		 */
		void Init(void) noexcept;
		/**
		 * @brief Finilize The scene manager 
		 */
		void Fini(void) noexcept;

		
		/**
		 * @brief Creates a new empty scene and returns the id of this scene (Scene is set as background Scene)
		 * 
		 * @return The new scene id or -1 if there is no other scenes can be created
		 */
		int CreateScene(void) noexcept;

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
		bool Load(int sceneID , const std::string& sceneName , bool clear_first = false) noexcept;

		/**
		 * @returns True if the scene with this id is loaded and false otherwise .
		 * @param SceneID The scene id
		 */
		bool IsLoaded(int SceneID) noexcept;
		
		/**
		 * @brief Saves the specified scene to a file (Based on Scene ID) .
		 * @param sceneID The Scene id
		 * @param sceneName The scene path to save the scene
		 * @return True if the scene (Scene ID) exists and path exist's
		 */
		bool Save(int sceneID, const std::string& sceneName) noexcept;

		/**
		 * @brief Deactivates the current scene and 
		 * activates a pre loaded scene (background scene) based on the id making it the active scene .
		 * @param sceneID The Scene id 
		 * @return True if the scene is background scene (not active) and ofcourse exists . 
		 */
		bool Activate(int sceneID) noexcept;

		/**
		 * @brief Destroyes a scene based on the id . If The id is the active scene then the last load
		 * requested scene will be activated as the active scene or if there is no other scene then no scene
		 * will exists .
		 * @param sceneID The scene id
		 * @return True if the scene exists and destroyed otherwise false
		 */
		bool Destroy(int sceneID) noexcept;

		/**
		 * @param sceneID The scene id
		 * \return True if scene exist's with this id , false otherwise 
		 */
		bool HasScene(int sceneID) noexcept;

		/**
		 * @brief Returns if exist's the current scene that is loaded .
		 */
		Scene* GetCurrentScene(void);

		/**
		 * @brief This method will be called by the engine update method when the logic update is finished
		 *  and the scene manager will process all pending commands
		 */
		void ProcessPendingCommands(void) noexcept;

	private:
		void ProcessCommand(const command& cmd) noexcept;

		void LoadSceneCommand(const command& cmd) noexcept;

		void SaveSceneCommand(const command& cmd) noexcept;

		void ActivateSceneCommand(const command& cmd) noexcept;

		void DestroySceneCommand(const command& cmd) noexcept;

		void CreateSceneCommand(const command& cmd) noexcept;

	private:
		int m_activeID;
		std::unordered_map<int , Scene*> m_scenes;
		int m_nextSceneID;
		Queue<command> m_pendingCommands;

		EngineContext& m_context;
		ObjectMap& m_objectMap;
		SerializeManager& m_serializeManager;
		SystemManager& m_systemManager;
		static SceneSerializer* s_sceneSerializer;
		IArchiveReader& m_reader;
		IArchiveWriter& m_writer;


	};

}

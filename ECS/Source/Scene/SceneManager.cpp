#include "SceneManager.hpp"

#include <IO.hpp>
namespace MultiStation {
	SceneSerializer* SceneManager::s_sceneSerializer = nullptr;
	
	SceneManager::SceneManager(
		EngineContext& ctx,
		ObjectMap& objMap,
		SerializeManager& manager,
		SystemManager& sysMan,
		IArchiveReader& reader,
		IArchiveWriter& writer
	) noexcept
		: m_context(ctx)  , m_objectMap(objMap) , m_serializeManager(manager) ,
		  m_reader(reader) , m_writer(writer) , m_systemManager(sysMan) {

		
		m_context.GetCurrentScene = [this]() -> Scene* {
			return this->GetCurrentScene();
			};
		m_context.CreateScene = [this]() -> int  {
			return this->CreateScene();
			};
		m_context.ActivateScene = [this](int sceneID) -> bool {
			return this->Activate(sceneID);
			};
		m_context.DestroyScene = [this](int sceneID) -> bool {
			return this->Destroy(sceneID);
			};
		m_context.HasScene = [this](int sceneID) -> bool {
			return this->HasScene(sceneID);
			};
		m_context.IsSceneLoaded = [this](int sceneID) -> bool {
			return this->IsLoaded(sceneID);
			};
		m_context.LoadScene = [this](int sceneID, const std::string& path, bool ha) -> bool {
			return this->Load(sceneID, path, ha);
			};
		m_context.SaveScene = [this](int sceneID, const std::string& path) -> bool {
			return this->Save(sceneID, path);
			};

		if (s_sceneSerializer == nullptr)
			s_sceneSerializer = new SceneSerializer(m_serializeManager);
		
		m_serializeManager.RegisterObject(GetObjectID<Scene>(), s_sceneSerializer);
		m_activeID = -1;
		m_nextSceneID = 0;
	}

	SceneManager::~SceneManager(void) noexcept {
		for (auto& [id, scene] : m_scenes) {
			delete scene;
		}

		m_scenes.clear();
	}

	// executes on main thread and when executes no other thread request anything
	void SceneManager::ProcessPendingCommands(void) noexcept {
		while (m_pendingCommands.Size()) {
			command cmd;
			if (m_pendingCommands.Pop(cmd)) {
				ProcessCommand(cmd);
			}
		}
	}


	/**
	 * @brief Returns if exist's the current scene that is loaded .
	 */
	Scene* SceneManager::GetCurrentScene(void) {
		if (!HasScene(m_activeID))
			return nullptr;
		return m_scenes[m_activeID];
	}


	void SceneManager::Init(void) noexcept {
		m_scenes[0] = new Scene(m_context, m_objectMap , UUID());
		m_activeID = 0;
		m_nextSceneID++;
		
		Load(m_activeID, "./Scene.txt", true);
		
		
	}

	void SceneManager::Fini(void) noexcept {
		Save(m_activeID, "./Scene.txt");
		ProcessPendingCommands();
	}



	/**
	 * @brief Creates a new empty scene and returns the id of this scene (Scene is set as background Scene)
	 *
	 * @return The new scene id or -1 if there is no other scenes can be created
	 */
	int SceneManager::CreateScene(void) noexcept { // Create is very simple for now just create a new scene 
		
		int SceneID = m_nextSceneID++;
		command cmd;
		cmd.sceneID = SceneID ;
		cmd.type = CMDType::CREATE;
		m_scenes[SceneID] = nullptr;
		m_pendingCommands.Push(cmd);
		return SceneID ;
	}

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
	bool SceneManager::Load(int sceneID, const std::string& sceneName, bool clear_first ) noexcept {
		// we should check if path exist's and is simple file but for now just let no check
		if (!HasScene(sceneID))
		{
			return false;
		}

		command cmd;
		cmd.clear_first = clear_first;
		cmd.path = sceneName;
		cmd.sceneID = sceneID;
		cmd.type = CMDType::LOAD;
		m_pendingCommands.Push(cmd);

		return true;
	}

	/**
	 * @returns True if the scene with this id is loaded and false otherwise .
	 * @param SceneID The scene id
	 */
	bool SceneManager::IsLoaded(int SceneID) noexcept{
		return false;
	}


	/**
	 * @brief Saves the specified scene to a file (Based on Scene ID) .
	 * @param sceneID The Scene id
	 * @param sceneName The scene path to save the scene
	 * @return True if the scene (Scene ID) exists and path exist's
	 */
	bool SceneManager::Save(int sceneID, const std::string& sceneName) noexcept{
		// we should check if path exist's and is simple file but for now just let no check
		if (!HasScene(sceneID))
		{
			return false;
		}

		command cmd;
		cmd.path = sceneName;
		cmd.sceneID = sceneID;
		cmd.type = CMDType::SAVE;
		m_pendingCommands.Push(cmd);

		return true;
	}

	/**
	 * @brief Deactivates the current scene and
	 * activates a pre loaded scene (background scene) based on the id making it the active scene .
	 * @param sceneID The Scene id
	 * @return True if the scene is background scene (not active) and ofcourse exists .
	 */
	bool SceneManager::Activate(int sceneID) noexcept{
		if (!HasScene(sceneID))
		{
			return false;
		}
		if (sceneID == m_activeID)
			return true;

		command cmd1;
		cmd1.sceneID = sceneID;
		cmd1.type = CMDType::ACTIVATE;

		command cmd2;
		cmd2.sceneID = m_activeID;
		cmd2.type = CMDType::DEACTIVATE;

		m_pendingCommands.Push(cmd1);
		m_pendingCommands.Push(cmd2);
		return true;
	}

	/**
	 * @brief Destroyes a scene based on the id . If The id is the active scene then the last load
	 * requested scene will be activated as the active scene or if there is no other scene then no scene
	 * will exists .
	 * @param sceneID The scene id
	 * @return True if the scene exists and destroyed otherwise false
	 */
	bool SceneManager::Destroy(int sceneID) noexcept{
		

		if (!HasScene(sceneID))
		{
			return false;
		}

		

		command cmd;
		cmd.sceneID = sceneID;
		cmd.type = CMDType::DESTROY;

		m_pendingCommands.Push(cmd);
		return true;
	}

	void SceneManager::ProcessCommand(const command& cmd) noexcept {
		switch (cmd.type) {
		case CMDType::LOAD:
			LoadSceneCommand(cmd);
			break;
		case CMDType::SAVE:
			SaveSceneCommand(cmd);
			break;
		case CMDType::ACTIVATE:
			ActivateSceneCommand(cmd);
			break;
		case CMDType::DEACTIVATE:
			break;
		case CMDType::DESTROY:
			DestroySceneCommand(cmd);
			break;
		case CMDType::CREATE:
			CreateSceneCommand(cmd);
			break;
		default:
			break;
		}
	}

	void SceneManager::LoadSceneCommand(const command& cmd) noexcept {
		int sceneID = cmd.sceneID;
		std::string path = cmd.path;
		bool clear_first = cmd.clear_first;
		if (!HasScene(sceneID))
		{
			return;
		}
		
		m_serializeManager.LoadObject(GetObjectID<Scene>(), m_scenes[sceneID], path.c_str());
	}

	void SceneManager::SaveSceneCommand(const command& cmd) noexcept{
		int sceneID = cmd.sceneID;
		std::string path = cmd.path;

		if (!HasScene(sceneID))
		{
			return;
		}

		m_serializeManager.SaveObject(GetObjectID<Scene>(), m_scenes[sceneID], path.c_str());
	}

	void SceneManager::ActivateSceneCommand(const command& cmd) noexcept{
		int sceneID = cmd.sceneID;
		if (!HasScene(sceneID))
		{
			return;
		}
		if (sceneID == m_activeID)
			return;

		std::span<ISystemModule*> modules = m_systemManager.GetModules();

		for (ISystemModule* module : modules) {
			module->OnSceneDeactivate(*m_scenes[m_activeID]);
		}


		m_activeID = sceneID;

		

		for (ISystemModule* module : modules) {
			module->OnSceneActivate(*m_scenes[m_activeID]);
		}
	}

	void SceneManager::DestroySceneCommand(const command& cmd) noexcept{
		auto it = m_scenes.find(cmd.sceneID);

		if (it == m_scenes.end())
			return;

		if (m_activeID == cmd.sceneID)
			m_activeID = -1;

		std::span<ISystemModule*> modules = m_systemManager.GetModules();

		for (ISystemModule* module : modules) {
			module->OnSceneDestroy(*it->second);
		}

		delete it->second;
		m_scenes.erase(it);

	}

	void SceneManager::CreateSceneCommand(const command& cmd) noexcept {
		int sceneID = cmd.sceneID;
		
		if (!HasScene(sceneID))
		{
			return;
		}
		

		m_scenes[sceneID] = new Scene(m_context, m_objectMap , UUID());

		std::span<ISystemModule*> modules = m_systemManager.GetModules();

		for (ISystemModule* module : modules) {
			module->OnSceneCreate(*m_scenes[sceneID]);
		}


		return;
	}


	bool SceneManager::HasScene(int sceneID) noexcept {
		auto it = m_scenes.find(sceneID);

		if (it == m_scenes.end())
			return false;

		return true;
	}


}

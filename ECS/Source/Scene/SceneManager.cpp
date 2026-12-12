#include "SceneManager.hpp"
#include <ranges>
#include <IO.hpp>
namespace MultiStation {
	SceneSerializer* SceneManager::s_sceneSerializer = nullptr;
	
	SceneManager::SceneManager(
		EngineContext& ctx,
		SerializeManager& manager,
		SystemManager& sysMan,
		IArchiveReader& reader,
		IArchiveWriter& writer,
		Project& proj
	) noexcept
		: m_context(ctx)  , m_serializeManager(manager) ,
		  m_reader(reader) , m_writer(writer) , m_systemManager(sysMan) ,
		  m_proj(proj) {

		
		m_context.GetSceneManager = [this]() -> SceneManager& {
			return *this;
			};

		if (s_sceneSerializer == nullptr)
			s_sceneSerializer = new SceneSerializer(m_serializeManager);
		
		m_serializeManager.RegisterObject(GetObjectID<Scene>(), s_sceneSerializer);
		m_activeID = 0;

		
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
		
		
		// Load project scenes
		auto it = m_proj.GetScenes().begin();
		for (it; it != m_proj.GetScenes().end(); it++) {
			command cmd;
			if (it->second.loaded == false) {
				continue;
			}
			cmd.sceneID = it->first;
			cmd.path = it->second.path;
			cmd.clear_first = false;

			m_scenes[cmd.sceneID] = new Scene(m_context, it->first);

			std::span<ISystemModule*> modules = m_systemManager.GetModules();

			for (ISystemModule* module : modules) {
				module->OnSceneCreate(*m_scenes[cmd.sceneID]);
			}

			LoadSceneCommand(cmd);


		}
		auto activeScene = m_proj.GetActiveScene();
		m_activeID = activeScene.has_value() ? activeScene.value() : (UUID)0;
		command cmd;
		if (m_activeID == 0) {
			
			m_activeID = cmd.sceneID;
			cmd.clear_first = false;
			CreateSceneCommand(cmd);
			
		}

		ActivateSceneCommand(cmd);
	}

	void SceneManager::Fini(void) noexcept {
		
	}
	








	const std::unordered_map<UUID, SceneRecord> SceneManager::GetProjectScenes(void) const noexcept {
		return m_proj.GetScenes();
	}


	std::vector<Scene*> SceneManager::GetScenes(void) noexcept{
		std::vector<Scene*> scenes;
		for (auto& [id, scene] : m_scenes) {
			scenes.push_back(scene);
		}
		return scenes;
	}

	const std::vector<Scene*> SceneManager::GetScenes(void) const noexcept{
		std::vector<Scene*> scenes;
		for (auto& [id, scene] : m_scenes) {
			scenes.push_back(scene);
		}
		return scenes;
	}


	Scene* SceneManager::GetScene(UUID sceneID) noexcept{
		return m_scenes.count(sceneID) != 0 ? m_scenes[sceneID] : nullptr;
	}

	const Scene* SceneManager::GetScene(UUID sceneID) const noexcept{
		return m_scenes.count(sceneID) != 0 ? m_scenes.find(sceneID)->second : nullptr;
	}

	std::unordered_map<UUID , SceneRecord> SceneManager::GetProjectScenes(void) noexcept {
		return m_proj.GetScenes();
	}


	bool SceneManager::ChangeScenePath(UUID scene, const std::string& path) noexcept {
		if (!HasScene(scene)) {
			return false;
		}
		MS_ENGINE_WARN("ChangeScenePath method is not implemented yet !");
		//SceneRecord record; this should go as command for thread safety
		//if (!m_proj.SetScenePath(scene, path))
		//	return false;
		return true;
	}





























	UUID SceneManager::CreateScene(void) noexcept { // Create is very simple for now just create a new scene 
		
		UUID SceneID ;
		command cmd;
		cmd.sceneID = SceneID ;
		cmd.type = CMDType::CREATE;
		m_scenes[SceneID] = nullptr;
		m_pendingCommands.Push(cmd);
		return SceneID ;
	}

	bool SceneManager::Load(UUID sceneID, bool clear_first ) noexcept {
		// we should check if path exist's and is simple file but for now just let no check
		if (!HasScene(sceneID))
		{
			return false;
		}

		command cmd;
		cmd.clear_first = clear_first;
		cmd.sceneID = sceneID;
		cmd.type = CMDType::LOAD;
		m_pendingCommands.Push(cmd);

		return true;
	}

	bool SceneManager::IsLoaded(UUID SceneID) noexcept{
		return m_scenes.count(SceneID) !=0 ;
	}


	bool SceneManager::Save(UUID sceneID) noexcept{
		// we should check if path exist's and is simple file but for now just let no check
		if (!HasScene(sceneID))
		{
			return false;
		}

		command cmd;
		cmd.path = "";
		cmd.sceneID = sceneID;
		cmd.type = CMDType::SAVE;
		m_pendingCommands.Push(cmd);

		return true;
	}

	bool SceneManager::Activate(UUID sceneID) noexcept{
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

	bool SceneManager::Destroy(UUID sceneID) noexcept{
		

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
		UUID sceneID = cmd.sceneID;
		bool clear_first = cmd.clear_first;
		if (!HasScene(sceneID))
		{
			return;
		}
		m_proj.SetSceneLoaded(sceneID);
		SceneRecord record;
		m_proj.GetScene(sceneID, record);
		
		m_serializeManager.LoadObject(GetObjectID<Scene>(), m_scenes[sceneID], record.path.c_str());
		m_proj.Save(m_serializeManager);
	}

	void SceneManager::SaveSceneCommand(const command& cmd) noexcept{
		UUID sceneID = cmd.sceneID;
		
		if (!HasScene(sceneID))
		{
			return;
		}
		SceneRecord record;
		IO::FileInfo info;
		IO::Info(m_proj.GetPath(), info);

		if (!m_proj.GetScene(sceneID, record)) {
			record.path = info.parent + "\\" + "Scene" + std::to_string(sceneID) + ".scene";
			record.loaded = true;
			record.sceneID = sceneID;
			m_proj.AddScene(record);
			
		}

		m_serializeManager.SaveObject(GetObjectID<Scene>(), m_scenes[sceneID], record.path.c_str());
		m_proj.Save(m_serializeManager);
	}

	void SceneManager::ActivateSceneCommand(const command& cmd) noexcept{
		UUID sceneID = cmd.sceneID;
		if (!HasScene(sceneID))
		{
			return;
		}
		if (sceneID == m_activeID)
			return;

		m_systemManager.OnSceneDeactivate(*m_scenes[m_activeID]);

		m_activeID = sceneID;
		SceneRecord record;
		if (m_proj.GetScene(sceneID, record)) {
			m_proj.ClearActiveScene();
			m_proj.SetActiveScene(m_activeID);
			// if scene is recorded saved one on project then do the activate change one
			// otherwise let a real saved scene a existing active one
		}
		
		m_proj.Save(m_serializeManager);
		
		m_systemManager.OnSceneActivate(*m_scenes[m_activeID]);
	}
	void SceneManager::DeactivateSceneCommand(const command& cmd) noexcept {
		m_proj.ClearActiveScene();
		m_activeID = 0;
	}
	void SceneManager::DestroySceneCommand(const command& cmd) noexcept{
		auto it = m_scenes.find(cmd.sceneID);

		if (it == m_scenes.end())
			return;

		if (m_activeID == cmd.sceneID)
			m_activeID = 0;

		m_systemManager.OnSceneDestroy(*m_scenes[cmd.sceneID]);

		// Remove the file all together
		SceneRecord record;
		if (m_proj.GetScene(cmd.sceneID, record)) {
			// maybe just let it to disk for now :( ?
		}

		delete it->second;
		m_proj.RemoveScene(it->first);
		m_scenes.erase(it);
		m_proj.Save(m_serializeManager);

	}

	void SceneManager::CreateSceneCommand(const command& cmd) noexcept {
		UUID sceneID = cmd.sceneID;
		
		

		m_scenes[sceneID] = new Scene(m_context , sceneID);

		m_systemManager.OnSceneCreate(*m_scenes[sceneID]);
		
		// thisscene exist's here i temporary except if we save it
		// This makes possible to create temporary scenes for everything we might 
		// need 

		return;
	}


	bool SceneManager::HasScene(UUID sceneID) noexcept {
		auto it = m_scenes.find(sceneID);

		if (it == m_scenes.end())
			return false;

		return true;
	}


}

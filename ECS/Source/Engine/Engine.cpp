#include "Engine.hpp"
#include <IO.hpp>
namespace MultiStation {

	Engine::Engine(void) noexcept {
		
		std::string asset_repo_path = "./Talos.repo";
		std::string proj_path = "./Talos.proj";
		IO::Create(asset_repo_path, false);
		IO::Create(proj_path, false);
		m_project = new Project(proj_path);
		m_project->Load(m_smanager);

		m_writer = new TextArchiveWriter();
		m_reader = new TextArchiveReader();
		m_assetRepository =
			std::make_unique<AssetRepository>(m_smanager, asset_repo_path);

		m_systemManager = new SystemManager(m_context);

		m_sceneManager = new SceneManager(
			m_context  , m_smanager , 
			*m_systemManager , *m_reader , *m_writer , *m_project
		);

		m_assetManager = new AssetManager( m_smanager , *m_assetRepository 
		);

		m_context.GetSerializer = [this]() -> SerializeManager& {
				return m_smanager;
			};

		m_context.GetAssetManager = [this]() -> AssetManager& {
				return *m_assetManager;
			};

		m_smanager.RegisterObject(GetObjectID<Project>(), &ProjectSerializer::GetInstance());

		
		
		
		
		
	}

	void Engine::OnUpdate(float dt) noexcept {
		
		// update systems
		m_systemManager->OnUpdate(dt);

		// update scene
		m_sceneManager->ProcessPendingCommands();
	}


	void Engine::OnEvent(Event& e)  noexcept {
		//m_systemManager->OnEvent(e);
	}

	Engine::~Engine(void) noexcept {
		delete m_sceneManager;
		delete m_systemManager;
	}


	void Engine::Init(void) noexcept {
		m_systemManager->InitModules();
		m_sceneManager->Init();
	}

	void Engine::Fini(void) noexcept{
		m_systemManager->FiniModules();
		m_sceneManager->Fini();
	}

}

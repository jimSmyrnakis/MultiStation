#include "Engine.hpp"
#include <IO.hpp>
namespace MultiStation {

	Engine::Engine(void) noexcept {
		
		
		m_writer = new TextArchiveWriter();
		m_reader = new TextArchiveReader();
		

		m_systemManager = new SystemManager(m_context);

		m_sceneManager = new SceneManager(
			m_context , m_objectMap , m_smanager , 
			*m_systemManager , *m_reader , *m_writer 
		);

		m_assetManager = new AssetManager(
			"AssetRepo.rep", m_smanager
		);

		m_context.GetSerializer = [this]() -> SerializeManager* {
				return &m_smanager;
			};

		m_context.GetAssetManager = [this]() -> AssetManager& {
				return *m_assetManager;
			};

		m_smanager.RegisterObject(GetObjectID<Project>(), &ProjectSerializer::GetInstance());

		std::string proj_path = "./project.proj";
		int fd;
		if (IO::Open(proj_path, IO::Access::READ, fd) == ErrorCode::SUCCESS) {
			m_project.Load(m_smanager);
		}
		
		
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
		m_sceneManager->Init();
		m_systemManager->InitModules();
	}

	void Engine::Fini(void) noexcept{
		m_systemManager->FiniModules();
		m_sceneManager->Fini();
	}

}

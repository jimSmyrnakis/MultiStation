#pragma once
#include "../Scene/SceneManager.hpp"
#include "../AssetManager/AssetManager.hpp"
#include <Media.hpp>
#include "../Serialization/Manager/SerializeManager.hpp"
#include "../System/SystemManager.hpp"
#include "Project.hpp"
#include "ProjectSerializer.hpp"
namespace MultiStation {
	class Engine {

	public:

		Engine(void) noexcept;

		~Engine(void) noexcept;

		/**
		 * @brief Updates the engine with a event , this way every system receives them 
		 * @note For moment each system takes every event 
		 * 
		 * @param e The event
		 */
		void OnEvent(Event& e) noexcept;

		/**
		 * @brief Updates all systems of the modules (all logic) and scene manager 
		 * 
		 * @param dt Delta Time
		 */
		void OnUpdate(float dt) noexcept;

		// SYSTEMS


		/**
		 * @brief If the type T inherits from the ISystemModule then it creates and adds
		 * the new module . Ofcourse calls Init and the system OnAttach methods
		 * parsing the context or scene .
		 * @warning Do not use this method inside the module init , Fini or System methods .
		 */
		template<typename T>
		bool AddModule(void) noexcept;

		/**
		 * @brief If the type T inherits from the ISystemModule then it removes and deletes
		 * the new module . Ofcourse calls system OnDettach  and module Fini methods
		 * parsing the context or scene before it deletes them .
		 * @warning Do not use this method inside the module init , Fini or System methods .
		 */
		template<typename T>
		bool RemoveModule(void) noexcept;

		/**
		 * @brief If the T inherits from ISystemModule and exist's it returns true otherwise false .
		 */
		template<typename T>
		bool HasModule(void) const noexcept;

		/**
		 * @brief If the T inherits from ISystemModule and exist's it returns the
		 * ISystemModule pointer to this module otherwise nullptr .
		 */
		template<typename T>
		const ISystemModule* GetModule(void) const noexcept;

		/**
		 * @brief Initializes the engine and all systems and modules
		 */
		void Init(void) noexcept;
		/**
		 * @brief Finalizes the engine and all systems and modules
		 */
		void Fini(void) noexcept;




	private:
		SceneManager* m_sceneManager;
		SystemManager* m_systemManager;
		std::unique_ptr<AssetRepository> m_assetRepository;
		AssetManager* m_assetManager;
		IArchiveReader* m_reader;
		IArchiveWriter* m_writer;
		EngineContext m_context;
		ObjectMap m_objectMap;
		SerializeManager m_smanager;
		Project* m_project;
	};

	// SYSTEM


	template<typename T>
	bool Engine::AddModule(void) noexcept {
		m_objectMap.AddModule<T>();
		return m_systemManager->AddModule<T>();
	}


	template<typename T>
	bool Engine::RemoveModule(void) noexcept {
		return m_systemManager->RemoveModule<T>();
	}


	template<typename T>
	bool Engine::HasModule(void) const noexcept {
		return m_systemManager->HasModule<T>();
	}


	template<typename T>
	const ISystemModule* Engine::GetModule(void) const noexcept {
		return m_systemManager->GetModule<T>();
	}

	
};

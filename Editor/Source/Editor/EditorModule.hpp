#pragma once
#include <ECS.hpp>
#include "../Controllers/SceneHierarchyController.hpp"
#include "../Controllers/InspectorController.hpp"
#include "../Services/SceneHierarchyService.hpp"
#include "../System/EditorSystem.hpp"
namespace MultiStation {
	class EditorModule : public ISystemModule {
	public:
		EditorModule(void)  = default;
		~EditorModule(void)  = default;
		EditorModule(const EditorModule&)  = delete;
		EditorModule& operator=(const EditorModule&)  = delete;
		EditorModule(EditorModule&&)  = delete;
		EditorModule& operator=(EditorModule&&)  = delete;

		/**
		 * 
		 */
		void Init(EngineContext& ctx) noexcept override;


		void Fini(EngineContext& ctx) noexcept override;

		ISystem& GetSystem(void) noexcept override;

	private:
		SceneHierarchyPanel* m_HierarchyPanel;
		SceneHierarchyController* m_HierarchyController;
		InspectorService* m_inspectorService;
		InspectorController* m_InspectorController;
		InspectorPanel* m_InspectorPanel;
		EngineContext* m_EngineContext;
		SceneHierarchyService* m_sceneHierarchyService;
		static Component::EntityInspectable s_entityComponentInspector;
		static Component::Transform3DInspectable s_entityTransformInspector;
		static Component::Camera3DInspectable s_entityCamera3DInspector;
		EditorSystem m_system;
	};
}	

#include "SceneHierarchyController.hpp"

namespace MultiStation {

	SceneHierarchyController::SceneHierarchyController(
		SceneHierarchyPanel& view,
		InspectorPanel& inspectorPanel,
		SceneHierarchyService& service) noexcept
		: m_view(view) , m_service(service), m_inspectorPanel(inspectorPanel) {
		
		
		Editor::AddActionTool("Save", [this]() {
			m_service.SaveActiveScene();
			});
		Editor::AddActionTool("SaveAll", [this]() {
			m_service.SaveAllScenes();
			});
		m_view.SetActionCreateScene([this]() {
			UUID newScene;
			m_service.CreateScene(newScene);
			});

		view.SetActionRightClick([this]() {
				

				SceneHierarchyAction action = m_view.GetLastAction();

				switch (action) {
				case SceneHierarchyAction::CreateChildEntity: {
					EntID out;
					m_service.CreateEntity(out , m_view.GetSelectedEntity() );
					break;
				}
				case SceneHierarchyAction::CreateRootEntity: {
					EntID out;
					m_service.CreateEntity(out);
					break;
				}
				case SceneHierarchyAction::RemoveEntity: {
					m_service.RemoveEntity(m_view.GetSelectedEntity());
					break;
				}
				default:
					break;
				}
			});
		
		m_view.SetActionLeftClick(
			[this]() {
				EntID selectedEntity = m_view.GetSelectedEntity();
				
				if (m_service.HasEntity(selectedEntity)) {
					m_inspectorPanel.SetSelectedEntity(selectedEntity);
				}
			}
		);

		m_view.SetOnActiveSceneChanged(
			[this](UUID scene) {
				m_service.ActivateScene(scene);
			}
		);

		m_view.SetActionDropEntity(
			[this](EntID* value) {
				EntID selectedEntity = m_view.GetSelectedEntity();
				
				m_service.SetParent(selectedEntity, *value);
			}
		);

	}

}

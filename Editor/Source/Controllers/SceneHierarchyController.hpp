#pragma once
#include "../Views/SceneHierarchyPanel.hpp"
#include "../Views/InspectorPanel.hpp"
#include "../Services/SceneHierarchyService.hpp"
namespace MultiStation{

	class SceneHierarchyController {

	public:

		SceneHierarchyController(
			SceneHierarchyPanel& view,
			InspectorPanel& inspectorPanel,
			SceneHierarchyService& service) noexcept;



	private:
		SceneHierarchyPanel& m_view;
		InspectorPanel& m_inspectorPanel;
		SceneHierarchyService& m_service;
	};
}

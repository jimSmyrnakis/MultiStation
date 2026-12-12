#include "InspectorController.hpp"

namespace MultiStation {

	InspectorController::InspectorController(
		InspectorPanel& inspectorPanel,
		InspectorService& inspectorService
	) noexcept : m_inspectorPanel(inspectorPanel),
		m_inspectorService(inspectorService) {
		
		m_inspectorPanel.SetOnAddComponentCallback([this](EntID entity, CompID component) {
			m_inspectorService.AddComponentToEntity(entity, component);
			}
		);

	}

}

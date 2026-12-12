#pragma once
#include "../Services/InspectorService.hpp"
#include "../Views/InspectorPanel.hpp"

namespace MultiStation
{
	class InspectorController {

	public:
		InspectorController(
			InspectorPanel& inspectorPanel,
			InspectorService& inspectorService
		) noexcept;



	private:
		InspectorPanel& m_inspectorPanel;
		InspectorService& m_inspectorService;
	};
}

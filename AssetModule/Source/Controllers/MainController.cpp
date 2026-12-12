#include "MainController.hpp"

namespace MultiStation {

	MainController::MainController(AssetBroswer& broswer, AssetInspector& inspector) noexcept : 
		m_broswer(broswer) , m_inspector(inspector)
	{


		m_broswer.SetSelectAssetCallback([this](UUID& asset) -> void {
			m_inspector.InspectAsset(asset);
			});
	

	}

}

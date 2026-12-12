#pragma once

#include "../Views/AssetBroswer.hpp"
#include "../Views/AssetInspector.hpp"
namespace MultiStation {

	class MainController {
	public:
		MainController(AssetBroswer& broswer, AssetInspector& inspector) noexcept;

	private:
		AssetBroswer& m_broswer;
		AssetInspector& m_inspector;
	};

}

#pragma once
#include <ECS.hpp>
#include "../System/AssetSystem.hpp"
#include "../Views/AssetBroswer.hpp"
#include "../Views/AssetInspector.hpp"
#include "../Controllers/MainController.hpp"
namespace MultiStation {

	class AssetModule : public ISystemModule {

	public :

		AssetModule(void) noexcept;

		void Init(EngineContext& ctx) noexcept override;


		void Fini(EngineContext& ctx) noexcept override;

		ISystem& GetSystem(void) noexcept override;

	private:

		AssetSystem* m_system;
		AssetBroswer* asset_broswer = nullptr;
		AssetInspector* asset_inspector = nullptr;
		MainController* mainController = nullptr;
	};

}

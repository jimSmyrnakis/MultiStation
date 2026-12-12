#include "Module.hpp"
#include "../Views/AssetBroswer.hpp"
#include <Common.hpp>
namespace MultiStation {
	
	AssetModule::AssetModule(void) noexcept : m_system(nullptr) {
		
	}
	


	void AssetModule::Init(EngineContext& ctx) noexcept {
		MS_ENGINE_INFO("Asset Module Init called !");
		// Register Assets
		ctx.GetAssetManager().RegisterAsset<Texture>();
		ctx.GetAssetManager().RegisterMetadata<TextureMetadata>();

		// Register Exporters
		ctx.GetAssetManager().RegisterExporter<Image2DExporter>();

		// Register Compilers
		ctx.GetAssetManager().RegisterCompiler<Texture2DCompiler>();

		// System
		m_system = new AssetSystem(ctx);

		// Views
		asset_broswer = new AssetBroswer(ctx);
		asset_inspector = new AssetInspector(ctx);

		// Services

		// Controllers
		mainController = new MainController(*asset_broswer, *asset_inspector);

		// Register View
		Editor::AddDrawable(asset_broswer);
		Editor::AddDrawable(asset_inspector);
		Editor::RegisterInspectable<Texture>(*(new TextureInspector()));
		
	}


	void AssetModule::Fini(EngineContext& ctx) noexcept {
		MS_ENGINE_INFO("Asset Module Finit called !");
	}

	ISystem& AssetModule::GetSystem(void) noexcept {
		return *m_system;
	}



}

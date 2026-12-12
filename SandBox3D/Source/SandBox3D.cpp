#include "mspch.h"
#include "SandBox3D.hpp"
#include <Editor.hpp>
#include <TransformModule.hpp>
#include <Renderer3DDS.hpp>
#include <AITextureModule.hpp>
#include <AssetModule.hpp>
namespace MultiStation {

	











	SandBox3D::SandBox3D(void) noexcept : Application("SandBox3D" ) {

	}
	SandBox3D::~SandBox3D(void) noexcept {

	}

	

	void SandBox3D::SetUp(Engine& engine) noexcept {
		
		//engine.AddModule<AITextureModule>();
		engine.AddModule<EditorModule>();
		engine.AddModule<Transform3DModule>();
		engine.AddModule<Renderer3DDSModule>();
		engine.AddModule<AssetModule>();
	}












	

	
}

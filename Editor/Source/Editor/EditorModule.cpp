#include "EditorModule.hpp"
namespace MultiStation {


	Component::EntityInspectable EditorModule::s_entityComponentInspector;
	Component::Transform3DInspectable EditorModule::s_entityTransformInspector;
	Component::Camera3DInspectable EditorModule::s_entityCamera3DInspector;

	void EditorModule::Init(EngineContext& ctx) noexcept {
		MS_ENGINE_INFO("Editor Module Init called !"); 
		m_EngineContext = &ctx;

		// Add icons
		Editor::AddIcon<Scene>(ASSET_FOLDER("Icons/Scene.png"));
		Editor::AddIcon<Component::Entity>(ASSET_FOLDER("Icons/Entity.png"));
		Editor::AddIcon<Component::Transform3D>(ASSET_FOLDER("Icons/Transform3D.png"));
		Editor::AddIcon<Component::Camera3D>(ASSET_FOLDER("Icons/Camera3D.png"));
		Editor::AddIcon("Save", ASSET_FOLDER("Icons/Save.png"));
		Editor::AddIcon("SaveAll", ASSET_FOLDER("Icons/SaveAll.png"));



		// ToolBox
		Editor::RegisterTool("Save");
		Editor::RegisterTool("SaveAll");

		// Register Inspectables to inspector registry in future
		Editor::RegisterInspectable<Component::Entity>(
			s_entityComponentInspector
		);
		Editor::RegisterInspectable<Component::Transform3D>(
			s_entityTransformInspector
		);
		Editor::RegisterInspectable<Component::Camera3D>(
			s_entityCamera3DInspector
		);
		
		// Register Components to scene
		Scene::RegisterComponent<Component::Entity>();
		Scene::RegisterComponent<Component::Transform3D>();
		Scene::RegisterComponent<Component::Camera3D>();
		
		// Attach Components to scene
		Scene::AttachComponent<Component::Entity>();
		Scene::AttachComponent<Component::Transform3D>();
		// Create ISerialize 
		Component::EntitySerializable* entity_serializer = new Component::EntitySerializable();
		Component::Transform3DSerializable* transf3D_serializer = new Component::Transform3DSerializable();
		
		// Register Serializable components
		ctx.GetSerializer().RegisterObject(GetObjectID<Component::Entity>(), entity_serializer);
		ctx.GetSerializer().RegisterObject(GetObjectID<Component::Transform3D>(), transf3D_serializer);
		// Register Inspectables to inspector registry in future 
		
		


		// Views
		m_HierarchyPanel = new SceneHierarchyPanel();
		m_InspectorPanel = new InspectorPanel();

		// Services
		m_sceneHierarchyService = new SceneHierarchyService(ctx);
		m_inspectorService = new InspectorService(ctx);
		 
		// Controllers
		m_HierarchyController = new SceneHierarchyController(
			*m_HierarchyPanel,
			*m_InspectorPanel , 
			*m_sceneHierarchyService);
		m_InspectorController = new InspectorController(
			*m_InspectorPanel,
			*m_inspectorService);
		;

		
		// set ups
		m_HierarchyPanel->SetEngineContext(ctx);
		m_InspectorPanel->SetEngineContext(ctx);
		

		Editor::AddDrawable(m_HierarchyPanel);
		Editor::AddDrawable(m_InspectorPanel);

		
	}


	void EditorModule::Fini(EngineContext& ctx) noexcept {
		MS_ENGINE_INFO("Editor Module Fini called !");
		delete m_HierarchyController;
		delete m_HierarchyPanel;
	}

	ISystem& EditorModule::GetSystem(void) noexcept {
		return m_system;
	}
	

}

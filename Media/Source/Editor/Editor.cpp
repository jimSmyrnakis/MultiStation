#include "Editor.hpp"
namespace MultiStation {

	
	EditorLayer& Editor::GetLayer(void) noexcept {
		return s_layer;
	}

	
	void Editor::AddDrawable(IDrawable* drawable) noexcept {
		s_layer.AddDrawable(drawable);
	}

	
	void Editor::RemoveDrawable(IDrawable* drawable) noexcept {
		s_layer.RemoveDrawable(drawable);
	}

	
	bool Editor::HasDrawable(IDrawable* drawable) noexcept {
		return s_layer.HasDrawable(drawable);
	}

	EditorLayer Editor::s_layer;



	IInspectable* Editor::GetInspectable(ObjID id) {
		return s_layer.GetInspectable(id);
	}


	bool Editor::HasInspectable(ObjID id){
		return s_layer.HasInspectable(id);
	}



	void Editor::AddIcon(const std::string& name, const std::string& path) noexcept {
		s_layer.AddIcon(name, path);
	}

	ImTextureID Editor::GetIcon(const std::string& name) noexcept {
		return s_layer.GetIcon(name);
	}

	bool Editor::HasIcon(const std::string& name) noexcept {
		return s_layer.HasIcon(name);
	}


	void Editor::RegisterTool(const std::string& name) noexcept {
		s_layer.RegisterTool(name);
	}

	void Editor::AddActionTool(const std::string& name, std::function<void(void)> action) noexcept {
		s_layer.AddActionTool(name, action);
	}
}

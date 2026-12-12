#pragma once
#include <ImGui.hpp>
#include <string>
#include <unordered_map>
#include <Platform.hpp>
namespace MultiStation {
	
	struct IconMeta {
		std::string name;
		std::string path;
		ImTextureID TextureHandle;
	};

	class IconRegistry {

	public:

		template<typename T>
		void AddIcon(const std::string& path) noexcept;

		template<typename T>
		ImTextureID GetIcon(void) noexcept;

		template<typename T>
		bool HasIcon(void) noexcept;

		void AddIcon(const std::string& name, const std::string& path) noexcept;

		ImTextureID GetIcon(const std::string& name) noexcept;

		bool HasIcon(const std::string& name) noexcept;

	private:
		std::unordered_map<std::string, IconMeta> m_icons;
	};


	template<typename T>
	void IconRegistry::AddIcon(const std::string& path) noexcept {
		std::string name = typeid(T).name();
		AddIcon(name, path);
	}

	template<typename T>
	ImTextureID IconRegistry::GetIcon(void) noexcept {
		std::string name = typeid(T).name();
		return GetIcon(name);
	} 

	template<typename T> 
	bool IconRegistry::HasIcon(void) noexcept {
		std::string name = typeid(T).name();
		return HasIcon(name);
	}

}

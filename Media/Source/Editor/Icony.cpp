#include "IconRegistry.hpp"
#include <ImGui.hpp>
#include <GLAD.hpp>
#define STB_IMAGE_STATIC
#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"
namespace MultiStation {

	static ImTextureID LoadTextureFromFile(const std::string& path) {
		int width, height, channels;
		unsigned char* data = stbi_load(path.c_str(), &width, &height, &channels, 4);
		if (!data) {
			MS_ERROR("Failed to load texture from file: {}", path);
			return 0;
		}
		GLuint texture_id;
		glGenTextures(1, &texture_id);
		glBindTexture(GL_TEXTURE_2D, texture_id);
		glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, width, height, 0, GL_RGBA, GL_UNSIGNED_BYTE, data);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
		glBindTexture(GL_TEXTURE_2D, 0);
		stbi_image_free(data);
		return (ImTextureID)(static_cast<uintptr_t>(texture_id));
	}

	void IconRegistry::AddIcon(const std::string& name, const std::string& path) noexcept {
		if (HasIcon(name)) {
			MS_WARN("Icon with name '{}' already exists. Overwriting.", name);
		}
		ImTextureID texture_id = LoadTextureFromFile(path);
		if (texture_id) {
			m_icons[name] = { .name = name , .path = path , .TextureHandle = texture_id };
		}
		else {
			MS_ERROR("Failed to load icon from path: {}", path);
		}
	}

	ImTextureID IconRegistry::GetIcon(const std::string& name) noexcept {
		auto it = m_icons.find(name);
		if (it != m_icons.end()) {
			return it->second.TextureHandle;
		}
		MS_WARN("Icon with name '{}' not found.", name);
		return 0;
	}

	bool IconRegistry::HasIcon(const std::string& name) noexcept {
		return m_icons.find(name) != m_icons.end();
	}

}

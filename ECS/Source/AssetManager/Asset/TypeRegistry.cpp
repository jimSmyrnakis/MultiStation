#include "TypeRegistry.hpp"

namespace MultiStation {

	Asset* AssetTypeRegistry::CreateAsset(const std::string& type) noexcept {
		auto it = m_typeRegistry.find(type);
		if (it == m_typeRegistry.end()) {
			return nullptr;
		}

		return m_typeRegistry[type]();
	}

	bool AssetTypeRegistry::HasRegister(const std::string& type) noexcept {
		return m_typeRegistry.count(type) != 0;
	}
}

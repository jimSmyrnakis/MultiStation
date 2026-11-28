#include "Registry.hpp"

namespace MultiStation {

	std::span<std::shared_ptr<IExporter>> ACPRegistry::GetExporters(void) noexcept {
		return m_exporters;
	}

	std::span<std::shared_ptr<Compiler>> ACPRegistry::GetCompilers(void) noexcept {
		return m_compilers;
	}

	std::span<std::shared_ptr<Linker>> ACPRegistry::GetLinkers(void) noexcept {
		return m_linkers;
	}
}

#pragma once

#include "Compiler.hpp"
#include "Exporter.hpp"
#include "Linker.hpp"

#include <vector>
#include <memory>
#include <span>
#include <type_traits>
#include <typeinfo>

namespace MultiStation {

	class ACPRegistry {

	public:

		// Registers one instance per concrete C++ type. Repeated registration succeeds
		// without replacing the existing instance. T must be default constructible.
		
		template<typename T>
		bool RegisterExporter(void) noexcept;

		template<typename T>
		bool RegisterCompiler(void) noexcept;

		template<typename T>
		bool RegisterLinker(void) noexcept;



		// Borrowed views; registering more processors can invalidate these spans.
		std::span<std::shared_ptr<IExporter>> GetExporters(void) noexcept;

		std::span<std::shared_ptr<Compiler>> GetCompilers(void) noexcept;

		std::span<std::shared_ptr<Linker>> GetLinkers(void) noexcept;


	private:


		std::vector<std::shared_ptr<IExporter>> m_exporters;
		std::vector<std::shared_ptr<Compiler>> m_compilers;
		std::vector<std::shared_ptr<Linker>> m_linkers;

	};

	template<typename T>
	bool ACPRegistry::RegisterExporter(void) noexcept {
		if constexpr (!std::is_base_of_v<IExporter, T> ||
			!std::is_default_constructible_v<T>) {
			return false;
		}
		else {
			for (const auto& exporter : m_exporters) {
				if (exporter && typeid(*exporter) == typeid(T)) return true;
			}
			m_exporters.push_back(std::make_shared<T>());
			return true;
		}
	}

	template<typename T>
	bool ACPRegistry::RegisterCompiler(void) noexcept {
		if constexpr (!std::is_base_of_v<Compiler, T> ||
			!std::is_default_constructible_v<T>) {
			return false;
		}
		else {
			for (const auto& compiler : m_compilers) {
				if (compiler && typeid(*compiler) == typeid(T)) return true;
			}
			m_compilers.push_back(std::make_shared<T>());
			return true;
		}
	}

	template<typename T>
	bool ACPRegistry::RegisterLinker(void) noexcept {
		if constexpr (!std::is_base_of_v<Linker, T> ||
			!std::is_default_constructible_v<T>) {
			return false;
		}
		else {
			for (const auto& linker : m_linkers) {
				if (linker && typeid(*linker) == typeid(T)) return true;
			}
			m_linkers.push_back(std::make_shared<T>());
			return true;
		}
	}

}

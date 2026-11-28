#pragma once

#include "Registry.hpp"
#include "../Metadata/MetadataManager.hpp"
#include "../Storage/AssetStorage.hpp"
namespace MultiStation {

	class ACP {

	public:

		ACP(
			AssetRepository& repo , 
			SerializeManager& smanager , 
			MetadataManager& mmanager ,
			AssetStorage& storage
		) noexcept;

		/**
		 * @brief Builds assets from a given file if there is an exporter supporting this 
		 * file extension  
		 * @param filepath The file location
		 * @return SUCCESS on succesfully created assets etc. 
		 */
		ErrorCode Build(const std::string& filepath) noexcept;

		/**
		 * @brief Exports a source using the first matching exporter and registers new sources.
		 * @param in Source path and export settings.
		 * @param out Receives the exported intermediate DAG.
		 * @return The export result, a validation or I/O error, or NOT_EXISTS if unmatched.
		 */
		ErrorCode Export(
			const IExporter::Input& in,
			DAG<IExporter::Output>& out) noexcept;

		/**
		 * @brief Compiles intermediate data and registers new assets for its source.
		 * @param in Intermediate data and compilation settings.
		 * @param out Receives the compiler output.
		 * @return The compiler result, a validation or I/O error, or NOT_EXISTS if unmatched.
		 */
		ErrorCode Compile(
			const Compiler::Input& in, 
			Compiler::Output& out
		) noexcept;

		template<typename T>
		bool RegisterExporter(void) noexcept;

		template<typename T>
		bool RegisterCompiler(void) noexcept;

		template<typename T>
		bool RegisterLinker(void) noexcept;

	private:
		AssetRepository& m_repo;
		SerializeManager& m_smanager;
		MetadataManager& m_mmanager;
		AssetStorage& m_assetStorage;
		ACPRegistry m_registry;

	};



	template<typename T>
	bool ACP::RegisterExporter(void) noexcept {
		return m_registry.RegisterExporter<T>();
	}

	template<typename T>
	bool ACP::RegisterCompiler(void) noexcept{
		return m_registry.RegisterCompiler<T>();
	}

	template<typename T>
	bool ACP::RegisterLinker(void) noexcept{
		return m_registry.RegisterLinker<T>();
	}

}

#pragma once
#include <Platform.hpp>
#include "../Metadata/IMetadata.hpp"
#include "../Intermediate/IIntermediateData.hpp"
#include <Utilities.hpp>
#include <span>
namespace MultiStation {

	class IExporter {

	public:
		

		struct Input {
			std::string source_path;
			std::string ext;
			std::shared_ptr<IMetadata> metadata;
		};


		struct Output {
			std::string key; // for fbx files this can be used as an id of the asset
			std::shared_ptr<IIntermediateData> data;

			// Export keys identify outputs within a source.
			bool operator==(const Output& other) const noexcept { return key == other.key; }
		};

		IExporter(void) noexcept = default;

		virtual ~IExporter(void) noexcept = default;


		virtual const std::string& SupportedMetadataType(void) const noexcept = 0;

		virtual bool CanExport(const Input& in) noexcept = 0;

		virtual ErrorCode Export(
			const Input& in , 
			DAG<Output>& intermedeate_dependencies
		) noexcept = 0;

	};

}

#pragma once
#include <Platform.hpp>
#include "../Intermediate/IIntermediateData.hpp"
#include "../Metadata/IMetadata.hpp"
#include "../Asset/Asset.hpp"
namespace MultiStation {
	class Compiler {
	public:
		struct Input {
			std::shared_ptr<IIntermediateData> data;
			UUID source_uuid;
			std::string key;
			Asset* asset;
		};

		struct Output {
		};
	public:

		Compiler(void) noexcept = default;
		
		virtual ~Compiler(void) noexcept = default;

		
		virtual const std::string& GetSupportedIntermediateType(void) const noexcept = 0;

		virtual const std::string& SupportedMetadataType(void) const noexcept = 0;

		virtual const std::string& GetProducedAssetType(void) const noexcept = 0;
		
		virtual ErrorCode Compile(const Input& in , Output& out) noexcept = 0;
	};
}

#pragma once
#include <ECS.hpp>

namespace MultiStation {

	class Texture2DCompiler : public Compiler {
	public:

		const std::string& GetSupportedIntermediateType(void) const noexcept override;

		const std::string& SupportedMetadataType(void) const noexcept override;

		const std::string& GetProducedAssetType(void) const noexcept override;

		ErrorCode Compile( Input& in, Output& out) noexcept override;
	};

}

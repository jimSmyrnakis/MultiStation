#pragma once
#include <Platform.hpp>
#include "../Intermediate/IIntermediateData.hpp"
#include "../Metadata/IMetadata.hpp"
#include "../Asset/Asset.hpp"
namespace MultiStation{

	class Linker {

	public:

		struct Input {
			std::shared_ptr<Asset> asset;
			UUID source_uuid;
			std::shared_ptr<IMetadata> metadata;
		};



		struct Output {

		};

	public:

		Linker(void) noexcept = default;

		virtual ~Linker(void) noexcept = default;

		virtual std::string& GetSupportAssetType(void) const noexcept = 0;

		virtual bool Link(const Input& in , Output& out) noexcept = 0;

	};

}

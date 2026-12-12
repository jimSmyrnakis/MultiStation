#pragma once
#include <ECS.hpp>
namespace MultiStation {

	class Image2DExporter : public IExporter{

	public:

		 const std::string& SupportedMetadataType(void) const noexcept override;

		 bool CanExport(const Input& in) noexcept override;

		 ErrorCode Export(
			const Input& in,
			DAG<Output>& intermedeate_dependencies
		) noexcept override;

	};

}

#pragma once
#include <Media.hpp>
#include <ECS.hpp>
namespace MultiStation {

	struct Image2DIntermedeate : IIntermediateData {
		
		Image2D image;

		const std::string& GetType(void) const noexcept override;

	};

}

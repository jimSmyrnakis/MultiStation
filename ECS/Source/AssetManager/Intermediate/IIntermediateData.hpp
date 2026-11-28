#pragma once
#include <string>

namespace MultiStation{

	struct IIntermediateData {
		virtual ~IIntermediateData(void) noexcept = default;

		virtual const std::string& GetType(void) const noexcept = 0;

	};

}

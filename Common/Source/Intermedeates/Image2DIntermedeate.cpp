#include "Image2DIntermedeate.hpp"

namespace MultiStation {
	const std::string& Image2DIntermedeate::GetType(void) const noexcept {
		static std::string type = "Image2DIntermedeate";
		return type;
	}
}

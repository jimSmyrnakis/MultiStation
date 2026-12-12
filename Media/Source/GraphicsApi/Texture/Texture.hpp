#pragma once
#include <Platform.hpp>
#include "../Format/Format.hpp"
namespace MultiStation {



	


	class Texture {

	public:

		enum Type {
			Tex1D,
			Tex2D,
			Tex3D,
			TexCube,
			Tex2DArray,
			Tex2DCubeArray
		};

		enum class Filter {
			Nearest,
			Linear
		};


		struct Format {
			uint16_t width;
			uint16_t height;
			uint16_t depth;
			uint8_t mipLevels;
			TextureExternalFormat channelExternal;
			TextureInternalFormat channelInternal;
			Type type;
			Filter magnificationFilter;
			Filter minificationFilter;
		};

		

	};
}

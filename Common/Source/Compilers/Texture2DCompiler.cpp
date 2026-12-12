#include "Texture2DCompiler.hpp"
#include "../Intermedeates/Image2DIntermedeate.hpp"
#include "../Assets/Texture.hpp"
namespace MultiStation {
	const std::string& Texture2DCompiler::GetSupportedIntermediateType(void) const noexcept {
		static std::string type = "Image2DIntermedeate";

		return type;
	}

	const std::string& Texture2DCompiler::SupportedMetadataType(void) const noexcept {
		static std::string type = "TextureMetadata";

		return type;
	}

	const std::string& Texture2DCompiler::GetProducedAssetType(void) const noexcept {
		static std::string type = "Texture";

		return type;
	}

	ErrorCode Texture2DCompiler::Compile(Input& in, Output& out) noexcept {
		Image2DIntermedeate* ref = ( Image2DIntermedeate*)in.data.get();
		Image2D& image = ref->image;
		Texture2D& texture = ((Texture*)in.asset)->GetTexture();

		Texture2DResolution res(image.Width, image.Height);
		void* data = malloc(image.Width * image.Height * 4);
		memcpy_s(data, image.Width * image.Height * 4, image.Pixels.data(), image.Pixels.size());
		
		texture.SetTexture(res, data, TextureExternalFormat::RGBA8);
		
		return ErrorCode::SUCCESS;
	}
}

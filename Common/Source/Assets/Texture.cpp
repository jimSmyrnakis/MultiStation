#include "Texture.hpp"
#define STB_IMAGE_STATIC
#define STB_IMAGE_IMPLEMENTATION
#include "../stb_image.h"

#define STB_IMAGE_WRITE_STATIC
#define STB_IMAGE_WRITE_IMPLEMENTATION
#include "../stb_image_write.h"

namespace MultiStation {

	


		
		Texture2D& Texture::GetTexture(void) noexcept {
			return m_graphicsTexture;
		}


		Texture::Texture(void) noexcept {
			ext = "texture";

		}

		std::string& Texture::GetMetadataType(void) noexcept {
			return m_metadataType;
		}

		const std::string& Texture::GetExt(void) const noexcept {
			return ext;
		}



		ErrorCode Texture::Load(const std::string& path) noexcept {
			int width = 0;
			int height = 0;
			int channels = 0;
			
			stbi_uc* pixels = stbi_load(
				path.c_str(),
				&width,
				&height,
				&channels,
				STBI_rgb_alpha
			);

			if (!pixels)
			{
				// Failed to load image.
				// stbi_failure_reason() provides the error description.
				return ErrorCode::FAILED_OPEN;
			}

			Texture2DResolution res(width, height, TextureInternalFormat::RGBA8);
			m_graphicsTexture.SetTexture(
				res,
				pixels,
				TextureExternalFormat::RGBA8
			);;
			TextureMetadata* meta = (TextureMetadata*)this->GetMetadata().get();
			if (meta) {
				meta->resolution = res;
			}
			return ErrorCode::SUCCESS;
		}

		ErrorCode Texture::Save(const std::string& path) noexcept {
			TextureMetadata* metadata = (TextureMetadata*)this->GetMetadata().get();
			constexpr int channels = 4;
			int width, height;
			width = m_graphicsTexture.GetRes().GetWidth();;
			height = m_graphicsTexture.GetRes().GetHeight();

			void* data = m_graphicsTexture.GetData();
			if (!data || width <= 0 || height <= 0)
				return ErrorCode::OPERATION_FAILED;

			// Prevent integer overflow when calculating stride.
			if (width > std::numeric_limits<int>::max() / channels)
				return ErrorCode::OPERATION_FAILED;

			const auto* pixels = static_cast<const uint8_t*>(data);

			const int stride = width * channels;

			if (stbi_write_png(
				path.c_str(),
				width,
				height,
				channels,
				pixels,
				stride
			) != 0) {
				return ErrorCode::OPERATION_FAILED;
			}

			return ErrorCode::SUCCESS;
		}

		ErrorCode Texture::Init(void) noexcept {
			TextureMetadata* metadata = (TextureMetadata*) this->GetMetadata().get();
			if (metadata)
				m_graphicsTexture.SetSampleProps(metadata->wrap, metadata->minification, metadata->magnification);
			
			return ErrorCode::SUCCESS;
		}

		ErrorCode Texture::Fini(void) noexcept {
			m_graphicsTexture.Unbind();
			m_graphicsTexture.SetUnit(0);

			return ErrorCode::SUCCESS;
		}


	

}

#pragma once

#include <Media.hpp>
#include <Platform.hpp>
#include <ECS.hpp>

namespace MultiStation {

	

		struct TextureMetadata : public IMetadata {

			Texture2DResolution resolution;
			TextureExternalFormat externalFormat;
			Texture2D::WRAP wrap;
			Texture2D::Filter minification;
			Texture2D::Filter magnification;

			virtual ~TextureMetadata(void) noexcept = default;

			virtual bool Serialize(IArchiveWriter& writer) noexcept override;

			virtual bool Deserialize(IArchiveReader& reader) noexcept override;

			DECLARE_METADATA_TYPE(TextureMetadata);
		};

		class TextureInspector : public IInspectable {
		public:

			void DrawElement(void* data) override;
		};

		class Texture : public Asset {


		public:

			Texture(void) noexcept;

			virtual std::string& GetMetadataType(void) noexcept override;

			virtual ErrorCode Load(const std::string& path) noexcept override;

			virtual ErrorCode Save(const std::string& path) noexcept override;

			virtual ErrorCode Init(void) noexcept override;

			virtual ErrorCode Fini(void) noexcept override;

			virtual const std::string& GetExt(void) const noexcept override;

			Texture2D& GetTexture(void) noexcept;

			DECLARE_ASSET_TYPE(Texture);

		private:
			friend TextureInspector;
			std::string m_metadataType = "TextureMetadata";
			Texture2D m_graphicsTexture;
		};
	
		

}


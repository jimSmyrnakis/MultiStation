#include "Texture.hpp"

namespace MultiStation {

	

		bool TextureMetadata::Serialize(IArchiveWriter& writer) noexcept {

			writer.BeginObject("Resolution");
			writer.WriteField("width", resolution.GetWidth());
			writer.WriteField("height", resolution.GetHeight());
			writer.WriteField("format", static_cast<int>(resolution.GetFormat()));
			writer.EndObject();


			writer.BeginObject("ExternalFormat");
			writer.WriteField("ExternalFormat", static_cast<int>(externalFormat));
			writer.EndObject();

			writer.BeginObject("Sample Props");
			writer.WriteField("Wrap", static_cast<int>(wrap));
			writer.WriteField("Minification", static_cast<int>(minification));
			writer.WriteField("Magnification", static_cast<int>(magnification));
			writer.EndObject();


			return true;
		}

		bool TextureMetadata::Deserialize(IArchiveReader& reader) noexcept {

			reader.BeginObject("Resolution");
			uint32_t width, height;
			int format;
			reader.ReadField("width", width);
			reader.ReadField("height", height);
			reader.ReadField("format", format);
			reader.EndObject();

			reader.BeginObject("ExternalFormat");
			int extFormat;
			reader.ReadField("ExternalFormat", extFormat);
			reader.EndObject();

			reader.BeginObject("Sample Props");
			int wrapInt, minInt, magInt;
			reader.ReadField("Wrap", wrapInt);
			reader.ReadField("Minification", minInt);
			reader.ReadField("Magnification", magInt);
			reader.EndObject();

			// fill the values
			resolution.SetWidth(width);
			resolution.SetHeight(height);
			resolution.SetFormat(static_cast<TextureInternalFormat>(format));

			this->externalFormat = static_cast<TextureExternalFormat>(extFormat);

			this->wrap = static_cast<Texture2D::WRAP>(wrapInt);

			this->magnification = static_cast<Texture2D::Filter>(magInt);
			this->minification = static_cast<Texture2D::Filter>(minInt);

			return true;
		}


	

}

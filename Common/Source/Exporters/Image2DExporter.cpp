#include "Image2DExporter.hpp"
#define STB_IMAGE_STATIC
#define STB_IMAGE_IMPLEMENTATION
#include "../stb_image.h"
#include "../Intermedeates/Image2DIntermedeate.hpp"
namespace MultiStation {

	const std::string& Image2DExporter::SupportedMetadataType(void) const noexcept {
		static std::string none = "";
		return none;
	}

	bool Image2DExporter::CanExport(const Input& in) noexcept {
		if (in.ext == ".jpg") {
			return true;
		}
		return false;
	}

	ErrorCode Image2DExporter::Export(
		const Input& in,
		DAG<Output>& dag
	) noexcept {
        const std::string& filepath = in.source_path;

        int width = 0;
        int height = 0;
        int channels = 0;
        stbi_set_flip_vertically_on_load(1);
        stbi_uc* pixels = stbi_load(
            filepath.c_str(),
            &width,
            &height,
            &channels,
            STBI_rgb_alpha
        );

        if (!pixels)
            return ErrorCode::OPERATION_FAILED;

        const size_t size =
            static_cast<size_t>(width) * height * 4;

        // RAII ownership of stb's allocation.
        std::unique_ptr<stbi_uc, decltype(&stbi_image_free)>
            memory(pixels, stbi_image_free);
        Output out;
        std::shared_ptr< Image2DIntermedeate> data = std::make_shared< Image2DIntermedeate>();

        data->image.Width = static_cast<uint32_t>(width);
        data->image.Height = static_cast<uint32_t>(height);

        data->image.Pixels.assign(pixels, pixels + size);

        out.data = data;
        dag.Add(out);
        return ErrorCode::SUCCESS;

	}

}

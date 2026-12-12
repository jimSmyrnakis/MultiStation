#include "ImagePipeline.hpp"
#include <IO.hpp>
#include <algorithm>
#include <cctype>
#include <limits>
#define STBI_NO_STDIO
#define STB_IMAGE_STATIC
#define STB_IMAGE_IMPLEMENTATION
#include "../ThirdParty/stb_image.h"

namespace MultiStation {
    namespace {
        const std::string IntermediateType = "AITextureIntermediate";
        const std::string AssetType = AITextureAsset::StaticTypeName();
        const std::string NoMetadata;
    }
    const std::string& AITextureIntermediate::GetType() const noexcept { return IntermediateType; }
    const std::string& AITextureExporter::SupportedMetadataType() const noexcept { return NoMetadata; }
    bool AITextureExporter::CanExport(const Input& in) noexcept {
        std::string ext = in.ext;
        std::transform(ext.begin(), ext.end(), ext.begin(),
            [](unsigned char c) { return static_cast<char>(std::tolower(c)); });
        return ext == ".png" || ext == ".jpg" || ext == ".jpeg" || ext == ".bmp"
            || ext == ".tga" || ext == ".psd" || ext == ".gif";
    }
    ErrorCode AITextureExporter::Export(const Input& in, DAG<Output>& out) noexcept {
        IO::FileInfo info{};
        if (IO::Info(in.source_path, info) != ErrorCode::SUCCESS || !info.size
            || info.size > (std::numeric_limits<int>::max)()) return ErrorCode::BAD_PARAMS;
        std::vector<uint8_t> bytes(static_cast<size_t>(info.size));
        int fd = -1;
        ErrorCode err = IO::Open(in.source_path, IO::Access::READ, fd);
        if (err != ErrorCode::SUCCESS) return err;
        uint32_t read = 0; bool eof = false;
        err = IO::Read(fd, bytes.data(), static_cast<uint32_t>(bytes.size()), read, eof);
        IO::Close(fd);
        if (err != ErrorCode::SUCCESS || read != bytes.size()) return ErrorCode::OPERATION_FAILED;
        int w = 0, h = 0, channels = 0;
        stbi_uc* decoded = stbi_load_from_memory(bytes.data(), static_cast<int>(bytes.size()),
            &w, &h, &channels, STBI_rgb_alpha);
        if (!decoded) return ErrorCode::OPERATION_FAILED;
        const uint64_t count = uint64_t(w) * uint64_t(h) * 4;
        if (w <= 0 || h <= 0 || count > (std::numeric_limits<uint32_t>::max)()) {
            stbi_image_free(decoded); return ErrorCode::BAD_PARAMS;
        }
        auto image = std::make_shared<AITextureIntermediate>();
        image->width = static_cast<uint32_t>(w); image->height = static_cast<uint32_t>(h);
        image->pixels.assign(decoded, decoded + static_cast<size_t>(count));
        stbi_image_free(decoded);
        Output node; node.key = "image"; node.data = image;
        return out.Add(node) ? ErrorCode::SUCCESS : ErrorCode::OPERATION_FAILED;
    }
    const std::string& AITextureCompiler::GetSupportedIntermediateType() const noexcept { return IntermediateType; }
    const std::string& AITextureCompiler::SupportedMetadataType() const noexcept { return NoMetadata; }
    const std::string& AITextureCompiler::GetProducedAssetType() const noexcept { return AssetType; }
    ErrorCode AITextureCompiler::Compile(Input& in, Output&) noexcept {
        auto* image = dynamic_cast<AITextureIntermediate*>(in.data.get());
        auto* asset = dynamic_cast<AITextureAsset*>(in.asset);
        if (!image || !asset) return ErrorCode::BAD_PARAMS;
        return asset->SetPixels(image->width, image->height, image->pixels)
            ? ErrorCode::SUCCESS : ErrorCode::BAD_PARAMS;
    }
}

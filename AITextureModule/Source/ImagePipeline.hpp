#pragma once
#include "TextureAsset.hpp"
#include <memory>

namespace MultiStation {
    struct AITextureIntermediate final : IIntermediateData {
        uint32_t width = 0, height = 0;
        std::vector<uint8_t> pixels;
        const std::string& GetType() const noexcept override;
    };
    class AITextureExporter final : public IExporter {
    public:
        const std::string& SupportedMetadataType() const noexcept override;
        bool CanExport(const Input& in) noexcept override;
        ErrorCode Export(const Input& in, DAG<Output>& out) noexcept override;
    };
    class AITextureCompiler final : public Compiler {
    public:
        const std::string& GetSupportedIntermediateType() const noexcept override;
        const std::string& SupportedMetadataType() const noexcept override;
        const std::string& GetProducedAssetType() const noexcept override;
        ErrorCode Compile(const Input& in, Output& out) noexcept override;
    };
}

#pragma once
#include <ECS.hpp>
#include <cstdint>
#include <vector>

namespace MultiStation {
    /// The pixels are stored as tightly packed, top-to-bottom RGBA8.
    class AITextureAsset final : public Asset {
    public:
        DECLARE_ASSET_TYPE(AITextureAsset)
        std::string& GetMetadataType() noexcept override;
        ErrorCode Load(const std::string& path) noexcept override;
        ErrorCode Save(const std::string& path) noexcept override;
        ErrorCode Init() noexcept override { return ErrorCode::SUCCESS; }
        ErrorCode Fini() noexcept override { return ErrorCode::SUCCESS; }
        bool SetPixels(uint32_t width, uint32_t height, const std::vector<uint8_t>& rgba);
        uint32_t Width() const noexcept { return m_width; }
        uint32_t Height() const noexcept { return m_height; }
        const std::vector<uint8_t>& Pixels() const noexcept { return m_pixels; }
        const std::string& GetExt(void) const noexcept override {
            static const std::string extension = "aitex";
            return extension;
        }
    private:
        uint32_t m_width = 0, m_height = 0;
        std::vector<uint8_t> m_pixels;
    };
}

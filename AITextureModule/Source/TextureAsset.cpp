#include "TextureAsset.hpp"
#include <IO.hpp>
#include <cstring>
#include <limits>

namespace MultiStation {
    namespace {
        struct Header { char magic[8]; uint32_t version, width, height; };
        constexpr char Magic[8] = {'A','I','T','E','X','0','1','\0'};
        bool PixelCount(uint32_t width, uint32_t height, size_t& size) {
            const uint64_t count = uint64_t(width) * height * 4;
            if (!width || !height || count > (std::numeric_limits<uint32_t>::max)()) return false;
            size = static_cast<size_t>(count);
            return true;
        }
        bool ReadExact(int fd, void* data, uint32_t size) {
            uint32_t done = 0; bool eof = false;
            return IO::Read(fd, data, size, done, eof) == ErrorCode::SUCCESS && done == size;
        }
        bool WriteExact(int fd, const void* data, uint32_t size) {
            uint32_t done = 0;
            return IO::Write(fd, const_cast<void*>(data), size, done) == ErrorCode::SUCCESS && done == size;
        }
    }
    std::string& AITextureAsset::GetMetadataType() noexcept { static std::string none; return none; }
    bool AITextureAsset::SetPixels(uint32_t width, uint32_t height, const std::vector<uint8_t>& rgba) {
        size_t size = 0;
        if (!PixelCount(width, height, size) || size != rgba.size()) return false;
        m_width = width; m_height = height; m_pixels = rgba;
        return true;
    }
    ErrorCode AITextureAsset::Save(const std::string& path) noexcept {
        size_t size = 0;
        if (!PixelCount(m_width, m_height, size) || size != m_pixels.size()) return ErrorCode::BAD_PARAMS;
        int fd = -1;
        ErrorCode err = IO::Open(path, IO::Access::WRITE, fd);
        if (err == ErrorCode::FILE_NOT_EXISTS) {
            err = IO::Create(path, false);
            if (err == ErrorCode::SUCCESS) err = IO::Open(path, IO::Access::WRITE, fd);
        }
        if (err != ErrorCode::SUCCESS) return err;
        Header header{}; std::memcpy(header.magic, Magic, sizeof(Magic));
        header.version = 1; header.width = m_width; header.height = m_height;
        bool ok = WriteExact(fd, &header, sizeof(header))
            && WriteExact(fd, m_pixels.data(), static_cast<uint32_t>(size));
        IO::Close(fd);
        return ok ? ErrorCode::SUCCESS : ErrorCode::OPERATION_FAILED;
    }
    ErrorCode AITextureAsset::Load(const std::string& path) noexcept {
        int fd = -1;
        ErrorCode err = IO::Open(path, IO::Access::READ, fd);
        if (err != ErrorCode::SUCCESS) return err;
        Header header{}; size_t size = 0;
        bool ok = ReadExact(fd, &header, sizeof(header))
            && std::memcmp(header.magic, Magic, sizeof(Magic)) == 0
            && header.version == 1 && PixelCount(header.width, header.height, size);
        IO::FileInfo info{};
        ok = ok && IO::Info(path, info) == ErrorCode::SUCCESS && info.size == sizeof(Header) + size;
        std::vector<uint8_t> pixels;
        if (ok) { pixels.resize(size); ok = ReadExact(fd, pixels.data(), static_cast<uint32_t>(size)); }
        IO::Close(fd);
        if (!ok) return ErrorCode::OPERATION_FAILED;
        m_width = header.width; m_height = header.height; m_pixels = std::move(pixels);
        return ErrorCode::SUCCESS;
    }
}

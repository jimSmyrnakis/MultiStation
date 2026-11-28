#pragma once
#include <Platform.hpp>
#include "../Serialization/ISerialize.hpp"

namespace MultiStation {
    class ProjectSerializer : public ISerialize {
    public:
        bool Serialize(void* ref, IArchiveWriter* archive) override;
        bool Deserialize(void* ref, IArchiveReader* archive) override;
        static ProjectSerializer& GetInstance() noexcept;
    };
}

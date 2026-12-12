#include "ProjectSerializer.hpp"
#include "Project.hpp"
#include <charconv>
#include <cstdint>

namespace MultiStation {
    ProjectSerializer& ProjectSerializer::GetInstance() noexcept {
        static ProjectSerializer serializer;
        return serializer;
    }
    bool ProjectSerializer::Serialize(void* ref, IArchiveWriter* archive) {
        if (!ref || !archive) return false;
        const auto& project = *static_cast<Project*>(ref);
        
        archive->BeginObject("Project");
        archive->WriteField("repository path", project.m_repoPath);
        archive->WriteField("has active scene", project.m_activeScene ? 1u : 0u);
        archive->WriteField("active scene", project.m_activeScene
            ? std::to_string(static_cast<uint64_t>(*project.m_activeScene)) : std::string());
        archive->EndObject();

        archive->BeginObject("Scenes");
        archive->WriteField("Count", static_cast<unsigned int>(project.m_projectScenes.size()));
        unsigned int index = 0;
        for (const auto& scene : project.m_projectScenes) {
            archive->BeginObject("Scene" + std::to_string(index++));
            archive->WriteField("uuid", std::to_string(static_cast<uint64_t>(scene.first)));
            archive->WriteField("loaded", scene.second.loaded ? 1u : 0u);
            archive->WriteField("path", scene.second.path);
            archive->EndObject();
        }
        archive->EndObject();
        return true;
    }
    static bool ParseUUID(const std::string& text, UUID& result) {
        uint64_t value = 0;
        const auto parsed = std::from_chars(text.data(), text.data() + text.size(), value);
        if (text.empty() || parsed.ec != std::errc() || parsed.ptr != text.data() + text.size()) return false;
        result = UUID(value);
        return true;
    }
    bool ProjectSerializer::Deserialize(void* ref, IArchiveReader* archive) {
        if (!ref || !archive) return false;
        auto& project = *static_cast<Project*>(ref);
        std::string repoPath, activeText;
        unsigned int hasActive = 0, count = 0;
        archive->BeginObject("Project");
        archive->ReadField("repository path", repoPath);
        archive->ReadField("has active scene", hasActive);
        archive->ReadField("active scene", activeText);
        archive->EndObject();
        if (hasActive > 1) return false;
        std::optional<UUID> active;
        if (hasActive) {
            UUID uuid(0);
            if (!ParseUUID(activeText, uuid)) return false;
            active = uuid;
        }
        std::unordered_map<UUID, SceneRecord> scenes;
        archive->BeginObject("Scenes");
        archive->ReadField("Count", count);
        for (unsigned int i = 0; i < count; ++i) {
            std::string uuidText;
            std::string path;
            unsigned int loaded = 0;
            archive->BeginObject("Scene" + std::to_string(i));
            archive->ReadField("uuid", uuidText);
            archive->ReadField("loaded", loaded);
            archive->ReadField("path", path);
            archive->EndObject();
            UUID uuid(0);
            SceneRecord record;
            
            if (!ParseUUID(uuidText, uuid) || loaded > 1 )
                return false;
            record.sceneID = uuid;
            record.path = path;
            record.loaded = loaded;
            scenes[uuid] = record;
        }
        archive->EndObject();
        if (active) {
            auto it = scenes.find(*active);
            if (it == scenes.end() ) return false;
        }
        project.m_repoPath = std::move(repoPath);
        project.m_projectScenes = std::move(scenes);
        project.m_activeScene = active;
        return true;
    }
}

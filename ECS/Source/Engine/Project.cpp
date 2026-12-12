#include "Project.hpp"
#include "ProjectSerializer.hpp"
#include "../Serialization/Manager/SerializeManager.hpp"
#include <IO.hpp>
namespace MultiStation {
    Project::Project(const std::string& path) noexcept : m_path(path) {}
    void Project::AddScene(const SceneRecord& record) noexcept { m_projectScenes.emplace(record.sceneID, record); }
    void Project::RemoveScene(UUID uuid) noexcept {
        m_projectScenes.erase(uuid);
        if (m_activeScene && *m_activeScene == uuid) m_activeScene.reset();
    }
    bool Project::SetSceneLoaded(UUID uuid) noexcept {
        auto it = m_projectScenes.find(uuid);
        if (it == m_projectScenes.end()) return false;
        it->second.loaded = true;
        return true;
    }
    bool Project::SetSceneUnloaded(UUID uuid) noexcept {
        auto it = m_projectScenes.find(uuid);
        if (it == m_projectScenes.end()) return false;
        it->second.loaded = false;
        if (m_activeScene && *m_activeScene == uuid) m_activeScene.reset();
        return true;
    }
    bool Project::SetActiveScene(UUID uuid) noexcept {
        auto it = m_projectScenes.find(uuid);
        if (it == m_projectScenes.end()) return false;
        m_activeScene = uuid;
        return true;
    }
    void Project::ClearActiveScene() noexcept { m_activeScene.reset(); }
    void Project::RepositoryPath(const std::string& path) noexcept { m_repoPath = path; }
    const std::string& Project::GetPath() const noexcept { return m_path; }
    const std::string& Project::GetRepositoryPath() const noexcept { return m_repoPath; }
    const std::unordered_map<UUID, SceneRecord>& Project::GetScenes() const noexcept { return m_projectScenes; }
    const std::optional<UUID>& Project::GetActiveScene() const noexcept { return m_activeScene; }
    ErrorCode Project::Save(SerializeManager& manager) noexcept {
        if (!manager.HasRegisterObject<Project>())
            manager.RegisterObject<Project>(&ProjectSerializer::GetInstance());
        return manager.SaveObject(GetObjectID<Project>(), this, m_path);
    }
    ErrorCode Project::Load(SerializeManager& manager) noexcept {
        if (!manager.HasRegisterObject<Project>())
            manager.RegisterObject<Project>(&ProjectSerializer::GetInstance());
        return manager.LoadObject(GetObjectID<Project>(), this, m_path);
    }

    bool Project::SetScenePath(UUID uuid, const std::string& path) noexcept {
        auto it = m_projectScenes.find(uuid);
        if (it == m_projectScenes.end()) return false;
        IO::FileInfo info;
        if (IO::Info(path, info) != ErrorCode::SUCCESS)
            return false;
        
        if (info.type != IO::FileType::FILE)
            return false;

        it->second.path = path;
        return true;
    }

    bool Project::GetScene(UUID uuid, SceneRecord& record) const noexcept {
        auto it = m_projectScenes.find(uuid);
        if (it == m_projectScenes.end()) return false;
        record = it->second;
        return true;
    }
}

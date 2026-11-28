#pragma once
#include <Platform.hpp>
#include <optional>
#include <string>
#include <unordered_map>

namespace MultiStation {
    class SerializeManager;
    class ProjectSerializer;

    // The path identifies the project file; repository paths are stored as supplied.
    class Project {
    public:
        /** @brief Creates a project associated with the given project file path. */
        explicit Project(const std::string& path = "") noexcept;
        /** @brief Adds a scene to the project with an unloaded state. */
        void AddScene(UUID uuid) noexcept;
        /** @brief Removes a scene from the project and clears it if active. */
        void RemoveScene(UUID uuid) noexcept;
        /** @brief Marks a project scene as loaded. */
        bool SetSceneLoaded(UUID uuid) noexcept;
        /** @brief Marks a project scene as unloaded and clears it if active. */
        bool SetSceneUnloaded(UUID uuid) noexcept;
        /** @brief Sets a project scene as active and marks it as loaded. */
        bool SetActiveScene(UUID uuid) noexcept;
        /** @brief Clears the active scene selection. */
        void ClearActiveScene() noexcept;
        /** @brief Sets the project's asset repository path. */
        void RepositoryPath(const std::string& path) noexcept;
        /** @brief Sets the project's path */
        void SetPath(const std::string& path) noexcept;
        /** @brief Returns the project file path. */
        const std::string& GetPath() const noexcept;
        /** @brief Returns the project's asset repository path. */
        const std::string& GetRepositoryPath() const noexcept;
        /** @brief Returns the project's scene UUIDs and loaded states. */
        const std::unordered_map<UUID, bool>& GetScenes() const noexcept;
        /** @brief Returns the active scene UUID, if one is selected. */
        const std::optional<UUID>& GetActiveScene() const noexcept;
        /** @brief Saves the project to its project file. */
        ErrorCode Save(SerializeManager& manager) noexcept;
        /** @brief Loads the project from its project file. */
        ErrorCode Load(SerializeManager& manager) noexcept;
    private:
        friend class ProjectSerializer;
        std::string m_path;
        std::unordered_map<UUID, bool> m_projectScenes;
        std::optional<UUID> m_activeScene;
        std::string m_repoPath;
    };
}

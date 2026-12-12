#include "InspectorService.hpp"

namespace MultiStation {
	InspectorService::InspectorService(EngineContext& context) noexcept : m_context(context) {
	}

	bool InspectorService::AddComponentToEntity(EntID entity, CompID component) noexcept {
		Scene* scene = m_context.GetSceneManager().GetCurrentScene();
		if (!scene) {
			MS_WARN("No active scene to add component to entity.");
			return false;
		}

		if (!scene->HasEntity(entity)) {
			MS_WARN("Entity does not exist in the current scene.");
			return false;
		}

		if (!scene->HasRegister(component)) {
			MS_WARN("Component type is not registered.");
			return false;
		}

		if (scene->HasComponent(entity, component)) {
			MS_WARN("Entity already has this component.");
			return false;
		}

		void* newComponent = scene->AddComponent(entity, component);
		if (!newComponent) {
			MS_WARN("Failed to add component to entity.");
			return false;
		}

		return true;
	}

	bool InspectorService::RemoveComponentFromEntity(EntID entity, CompID component) noexcept{

		Scene* scene = m_context.GetSceneManager().GetCurrentScene();
		if (!scene) {
			MS_WARN("No active scene to remove component from entity.");
			return false;
		}
		if (!scene->HasEntity(entity)) {
			MS_WARN("Entity does not exist in the current scene.");
			return false;
		}
		if (!scene->HasRegister(component)) {
			MS_WARN("Component type is not registered.");
			return false;
		}
		if (!scene->HasComponent(entity, component)) {
			MS_WARN("Entity does not have this component.");
			return false;
		}
		bool removed = scene->RemoveComponent(entity, component);
		if (!removed) {
			MS_WARN("Failed to remove component from entity.");
			return false;
		}
		return true;

	}

	std::span<const CompID> InspectorService::GetEntityComponents(EntID entity) noexcept {
		Scene* scene = m_context.GetSceneManager().GetCurrentScene();
		if (!scene) {
			MS_WARN("No active scene to get components from entity.");
			return {};
		}
		if (!scene->HasEntity(entity)) {
			MS_WARN("Entity does not exist in the current scene.");
			return {};
		}
		std::span<const CompID> componentsSpan = scene->GetEntityComponentsIDs(entity);
		return componentsSpan;
	}
}

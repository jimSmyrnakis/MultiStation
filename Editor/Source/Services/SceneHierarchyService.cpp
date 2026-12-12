#include "SceneHierarchyService.hpp"
#include <Common.hpp>
namespace MultiStation {

	SceneHierarchyService::SceneHierarchyService(EngineContext& ctx) : m_context(ctx) {

	}

	bool SceneHierarchyService::CreateScene(UUID& uuid) noexcept {
		uuid = m_context.GetSceneManager().CreateScene();
		return true;
	}

	bool SceneHierarchyService::DestroyScene(UUID uuid) noexcept{
		return m_context.GetSceneManager().Destroy(uuid);
	}

	void SceneHierarchyService::ActivateScene(UUID scene) noexcept{
		m_context.GetSceneManager().Activate(scene);
	}

	bool SceneHierarchyService::HasEntity(EntID entity) const noexcept {
		Scene* scene = m_context.GetSceneManager().GetCurrentScene();
		if (scene == nullptr) {
			return false;
		}
		return scene->HasEntity(entity);
	}

	bool SceneHierarchyService::CreateEntity(EntID& out, EntID parent) noexcept {
		Scene* scene = m_context.GetSceneManager().GetCurrentScene();
		if (scene == nullptr) {
			return false;
		}
		EntID newEnt = scene->CreateEntity();
		out = 
			newEnt;
		if ( newEnt == nullEntity) {
			return false;
		}

		Component::Entity* ent = scene->GetComponent<Component::Entity>(newEnt);
		ent->id = newEnt;
		scene->SetParent(newEnt, parent);
		return true;
	}

	bool SceneHierarchyService::SetParent(EntID entity, EntID parent) noexcept{
		Scene* scene = m_context.GetSceneManager().GetCurrentScene();
		if (scene == nullptr) {
			return false;
		}


		return scene->SetParent(entity, parent);
	}

	bool SceneHierarchyService::CreateEntity(EntID& out) noexcept{
		Scene* scene = m_context.GetSceneManager().GetCurrentScene();
		if (scene == nullptr) {
			return false;
		}
		EntID newEnt = scene->CreateEntity();
		if (newEnt == nullEntity) {
			return false;
		}

		Component::Entity* ent = scene->GetComponent<Component::Entity>(newEnt);
		Component::Transform3D* tr =
			scene->GetComponent<Component::Transform3D>(newEnt);
		if (ent)
			ent->id = newEnt;

		out = newEnt;

		return true;
	}

	bool SceneHierarchyService::SaveActiveScene(void) noexcept {
		Scene* scene = m_context.GetSceneManager().GetCurrentScene();
		if (scene == nullptr) {
			return false;
		}
		return m_context.GetSceneManager().Save(scene->GetUUID());
	}

	bool SceneHierarchyService::SaveAllScenes(void) noexcept{
		for (auto& scene : m_context.GetSceneManager().GetScenes()) {
			m_context.GetSceneManager().Save(scene->GetUUID());
		}
		return true;
	}

	bool SceneHierarchyService::RemoveEntity(EntID entity) noexcept{
		Scene* scene = m_context.GetSceneManager().GetCurrentScene();
		if (scene == nullptr) {
			return false;
		}

		return scene->RemoveEntity(entity);
	}

}

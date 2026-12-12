#include "Scene.hpp"

namespace MultiStation {
	
	Scene::Scene(EngineContext& context ,  UUID uuid) noexcept
		: m_engineContext(context)  ,  m_sceneUUID(uuid) {
		
		is_dirty = false;
	}

	UUID Scene::GetUUID(void) const noexcept {
		return m_sceneUUID;
	}

	void Scene::SetUUID(UUID uuid) noexcept {
		m_sceneUUID = uuid;
	}
	
	bool Scene::RemoveEntity(EntID entity) noexcept {
		is_dirty = true;
		if (!m_ecsRegistry.HasEntity(entity)) {
			return false;
		}
		
		if (!m_sceneGraph.RemoveEntity(entity)) {
			return false;
		}

		return m_ecsRegistry.RemoveEntity(entity);
	}

	
	EntID Scene::CreateEntity(void) noexcept {
		EntID new_ent = m_ecsRegistry.CreateEntity();
		m_sceneGraph.AddEntity(new_ent);
		for (CompID comp : s_attachedComponents) {
			m_ecsRegistry.AddComponent(new_ent, comp);
		}
		is_dirty = true;
		return new_ent;
	}

	
	bool Scene::HasEntity(EntID entity) const noexcept {
		return m_ecsRegistry.HasEntity(entity);
	}

	
	std::span<const EntID> Scene::GetAllEntities(void) const noexcept {
		return m_ecsRegistry.GetAllEntities();
		
	}

	
	bool  Scene::SetParent(EntID entity, EntID parent) noexcept {
		if (!m_ecsRegistry.HasEntity(entity) ||
			((parent != rootEntity) && !m_ecsRegistry.HasEntity(parent) ) ) {
			return false;
		}
		is_dirty = true;
		return m_sceneGraph.SetParent(entity, parent);
	}

	
	bool Scene::GetParent(EntID entity, EntID& out) const noexcept {
		if (!m_ecsRegistry.HasEntity(entity) ) {
			return false;
		}
		return m_sceneGraph.GetParent(entity, out);
	}

	std::vector<CompID> Scene::s_attachedComponents;
	
	std::span<const EntID> Scene::GetChildren(EntID entity) const noexcept {
		if (!m_ecsRegistry.HasEntity(entity) && (entity != rootEntity) ) {
			return {};
		}
		return m_sceneGraph.GetChilds(entity);
	}


	// Untemplated types
	
	void* Scene::GetComponent(CompID component, EntID entity) noexcept {
		return m_ecsRegistry.GetComponent(component, entity);
	}

	
	void* Scene::GetComponents(CompID component) noexcept {
		return m_ecsRegistry.GetComponents(component);
	}

	
	bool Scene::HasRegister(CompID component) noexcept {
		return ECSRegistry::HasRegister(component);
	}

	
	size_t Scene::SizeOfComponent(CompID component) noexcept {
		return m_ecsRegistry.SizeOfComponent(component);
	}

	
	size_t Scene::Count(CompID component) noexcept {
		return m_ecsRegistry.Count(component);
		
	}


	
	bool Scene::HasComponent(EntID entity, CompID component) noexcept {
		return m_ecsRegistry.HasComponent(entity, component);
	}

	std::span< const CompID> Scene::GetEntityComponentsIDs(EntID entity) const noexcept {
		return m_ecsRegistry.GetSignatureOf(entity);
	}

	std::span<const CompID> Scene::GetRegisteredComponents(void) noexcept {
		return ECSRegistry::GetRegisteredComponents();
	}

	bool Scene::AttachComponent(CompID component) noexcept {
		if (!HasRegister(component)) {
			return false;
		}
		
		auto it = std::find(s_attachedComponents.begin(), s_attachedComponents.end(), component);
		if (it != s_attachedComponents.end()) {
			return false; // already attached
		}
		s_attachedComponents.push_back(component);

		
		
		
		
		return true;
	}

	bool Scene::RemoveComponent(EntID entity, CompID component) noexcept {
		auto it = std::find(s_attachedComponents.begin(), s_attachedComponents.end(), component);
		if (it != s_attachedComponents.end()) {
			return false; // attached cannot removed
		}
		is_dirty = true;
		return m_ecsRegistry.RemoveComponent(entity, component);
	}

	void* Scene::AddComponent(EntID entity, CompID component) noexcept {

		is_dirty = true;
		return m_ecsRegistry.AddComponent(entity, component);
	}

	void* Scene::ReplaceComponent(EntID entity, CompID component) noexcept {
		is_dirty = true;
		return m_ecsRegistry.ReplaceComponent(entity, component);
	}


	const std::string& Scene::GetName(CompID component) const noexcept {
		return m_ecsRegistry.GetName(component);
	}

	CompID Scene::GetComponentIDByName(std::string& name) {
		return m_ecsRegistry.GetComponentIDByName(name);
	}

	bool Scene::IsDirty(void) const noexcept {
		return is_dirty;
	}
}

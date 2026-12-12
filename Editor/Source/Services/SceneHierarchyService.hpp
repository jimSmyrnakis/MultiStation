#pragma once
#include <ECS.hpp>
namespace MultiStation {
	class SceneHierarchyService {
	public:
		SceneHierarchyService(EngineContext& ctx);

		void ActivateScene(UUID scene) noexcept;
		
		bool SetParent(EntID entity, EntID parent) noexcept;

		bool CreateEntity(EntID& out, EntID parent) noexcept;

		bool CreateEntity(EntID& out) noexcept;

		bool RemoveEntity(EntID entity) noexcept;

		bool HasEntity(EntID entity) const noexcept;

		bool CreateScene(UUID& uuid) noexcept;

		bool DestroyScene(UUID uuid) noexcept;

		bool SaveActiveScene(void) noexcept;

		bool SaveAllScenes(void) noexcept;
	private:
		 
		EngineContext& m_context;
	};
}

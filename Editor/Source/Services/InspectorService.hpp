#pragma once


#include <ECS.hpp>

namespace MultiStation {

	class InspectorService {

	public:
		InspectorService(EngineContext& context) noexcept;
		InspectorService(const InspectorService&) = delete;
		InspectorService(InspectorService&&) = delete;
		InspectorService& operator=(const InspectorService&) = delete;
		InspectorService& operator=(InspectorService&&) = delete;
		
		bool AddComponentToEntity(EntID entity, CompID component) noexcept;

		bool RemoveComponentFromEntity(EntID entity, CompID component) noexcept;

		std::span<const CompID> GetEntityComponents(EntID entity) noexcept;

	private:
		EngineContext& m_context;

	};

}

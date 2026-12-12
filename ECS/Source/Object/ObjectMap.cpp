#include "ObjectMap.hpp"

namespace MultiStation {

	/** @brief Known component type IDs mapped to their runtime object type IDs. */
	std::unordered_map<CompID, ObjID> ObjectMap::m_comps;
	/** @brief Known module type IDs mapped to their runtime object type IDs. */
	std::unordered_map<ModuleID, ObjID> ObjectMap::m_mdls;

	bool ObjectMap::GetComponentObjectMap(
		CompID component_id,
		ObjID& object_id)
	{
		auto it = m_comps.find(component_id);

		if (it == m_comps.end())
			return false;

		object_id = it->second;
		return true;
	}

	bool ObjectMap::GetModuleObjectMap(
		ModuleID module_id,
		ObjID& object_id)
	{
		auto it = m_mdls.find(module_id);

		if (it == m_mdls.end())
			return false;

		object_id = it->second;
		return true;
	}

}

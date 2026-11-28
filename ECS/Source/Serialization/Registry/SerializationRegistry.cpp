#include "SerializationRegistry.hpp"

namespace MultiStation {





	bool SerializationRegistry::RegisterObject(ObjID id, ISerialize* serialize) {
		if ((serialize == nullptr))
			return false;

		m_objectsMap[id] = serialize;
		return true;
	}


	void SerializationRegistry::UnregisterObject(ObjID id) {
		m_objectsMap.erase(id);
	}





	bool SerializationRegistry::HasRegisterObject(ObjID id) const {
		return m_objectsMap.count(id) != 0;
	}



	bool SerializationRegistry::SerializeObject(
		ObjID id,
		void* object,
		IArchiveWriter& archive
	) {
		auto it = m_objectsMap.find(id);

		if (it == m_objectsMap.end())
			return false;

		return it->second->Serialize(object, &archive);
	}

	bool SerializationRegistry::DeserializeObject(
		ObjID id, void* obj, IArchiveReader& reader) {
		auto it = m_objectsMap.find(id);

		if (it == m_objectsMap.end())
			return false;

		return it->second->Deserialize(obj, &reader);
	}

}

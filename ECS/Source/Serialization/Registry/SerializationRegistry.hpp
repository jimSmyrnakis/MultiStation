#pragma once
#include "../ISerialize.hpp"
#include <unordered_map>
#include "../../Globals/Globals.hpp"

/**
 * @author Dimitris Smyrnakis
 * @file SerializationRegistry.hpp
 * @brief This file contains the Serialization Registry class , responsible for registration 
 * serialization and deserialization of Components , Systems and General Objects .  
 * @version 0.1
 */
namespace MultiStation{
	
	/**
	 * @class SerializationRegistry
	 * @brief Responsible for registration 
	 * serialization and deserialization of Components and General Objects like the systems .  
	 * Is used by the scene to serialize / deserialize all it's entities , components , systems
	 * and General Objects . This class makes it easy a Module to register for serialization 
	 * their own Components , System (Settings for the System from their point of view)  via the support
	 * for extra object's for serialization (Meaning their changes remain for ever in a scene ) .
	 */
	class SerializationRegistry {
	public:
		SerializationRegistry(void) = default;
		


		
		bool RegisterObject(ObjID id , ISerialize* serialize);
		
		void UnregisterObject(ObjID id);

		bool HasRegisterObject(ObjID id) const;

		bool SerializeObject(
			ObjID id, void* obj, IArchiveWriter& writer);

		bool DeserializeObject(
			ObjID id, void* obj, IArchiveReader& reader);


	private:
		
		std::unordered_map<ObjID, ISerialize*> m_objectsMap;
	};




	



}

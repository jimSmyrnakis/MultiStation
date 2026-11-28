#pragma once
#include "../Registry/SerializationRegistry.hpp"

namespace MultiStation {

	class SerializeManager {

	public:


		SerializeManager(void) noexcept;

		bool RegisterObject(ObjID id, ISerialize* serialize);

		template<typename T>
		bool RegisterObject(ISerialize* serialize);

		void UnregisterObject(ObjID id);

		template<typename T>
		void UnregisterObject(void);

		bool HasRegisterObject(ObjID id) const;

		template<typename T>
		bool HasRegisterObject(void) const;


	public: 
		bool SerializeObject(
			ObjID id, void* obj);

		bool DeserializeObject(
			ObjID id, void* obj);

		IArchiveReader* GetReader(void);

		IArchiveWriter* GetWriter(void);


	public: // Save / Load methods 

		ErrorCode SaveObject(
			ObjID type,
			void* object,
			const std::string& path
		);

		ErrorCode LoadObject(
			ObjID type,
			void* object,
			const std::string& path
		);
		
	

	private:
		SerializationRegistry	m_registry	;
		IArchiveReader*			m_reader	;
		IArchiveWriter*			m_writer	;
	};








	template<typename T>
	bool SerializeManager::RegisterObject(ISerialize* serialize) {
		return RegisterObject(GetObjectID<T>(), serialize);
	}
	template<typename T>
	void SerializeManager::UnregisterObject(void) {
		return UnregisterObject(GetObjectID<T>());
	}
	template<typename T>
	bool SerializeManager::HasRegisterObject(void) const {
		return HasRegisterObject(GetObjectID<T>());
	}


}

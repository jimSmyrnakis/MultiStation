#include "SerializeManager.hpp"
#include "../Archive/TextArchive.hpp"
#include <IO.hpp>
namespace MultiStation {

	SerializeManager::SerializeManager(void) noexcept {
		m_reader = new TextArchiveReader();
		m_writer = new TextArchiveWriter();
	}


	bool SerializeManager::RegisterObject(ObjID id, ISerialize* serialize) {
		return m_registry.RegisterObject(id, serialize);
	}


	void SerializeManager::UnregisterObject(ObjID id) {
		m_registry.UnregisterObject(id);
	}





	bool SerializeManager::HasRegisterObject(ObjID id) const {
		return m_registry.HasRegisterObject(id);
	}


	bool SerializeManager::SerializeObject(
		ObjID id, void* obj) {
		return m_registry.SerializeObject(id, obj, *m_writer);
	}

	bool SerializeManager::DeserializeObject(
		ObjID id, void* obj){
		return m_registry.DeserializeObject(id, obj, *m_reader);
	}


	ErrorCode SerializeManager::SaveObject(
		ObjID type,
		void* object,
		const std::string& path
	) {
		if (!object) {
			return ErrorCode::BAD_PARAMS;
		}
		if (!m_registry.HasRegisterObject(type)) {
			return ErrorCode::NOT_EXISTS;
		}

		int handle;
		ErrorCode io_res = IO::Open(path.c_str(), IO::Access::WRITE, handle);
		if (io_res != ErrorCode::SUCCESS) {
			if (io_res == ErrorCode::FILE_NOT_EXISTS) {
				io_res = IO::Create(path.c_str(), false);
				if (io_res != ErrorCode::SUCCESS) {
					return io_res;
				}
				io_res = IO::Open(path.c_str(), IO::Access::WRITE, handle);
				if (io_res != ErrorCode::SUCCESS) {
					return io_res;
				}
			}
			else {
				return io_res;
			}
		}

		

		IArchiveWriter* writer = m_writer;
		if (!writer) {
			MS_ASSERT(false, "Archive Writer is null");
			return ErrorCode::OPERATION_FAILED;
		}
		writer->ClearBuffer();
		bool result = m_registry.SerializeObject(type, object, *writer);

		if (!result) {
			IO::Close(handle);
			return ErrorCode::OPERATION_FAILED;
		}

		
		uint32_t writed;
		io_res = IO::Write(handle, writer->GetBuffer(), writer->GetCount(), writed);

		IO::Close(handle);
		
		
		return io_res;
	}

	ErrorCode SerializeManager::LoadObject(
		ObjID type,
		void* object,
		const std::string& path
	) {
		if (!object) {
			return ErrorCode::BAD_PARAMS;
		}
		if (!m_registry.HasRegisterObject(type)) {
			return ErrorCode::NOT_EXISTS;
		}
		IArchiveReader* reader = m_reader;
		if (!reader) {
			MS_ASSERT(false, "Archive Reader is null");
			return ErrorCode::OPERATION_FAILED;
		}

		int handle;
		size_t size = 0;
		ErrorCode io_res = IO::Open(path.c_str(), IO::Access::READ, handle );
		if (io_res != ErrorCode::SUCCESS) {
				return io_res;
		}
		IO::FileInfo info;
		io_res = IO::Info(path, info);
		if (io_res != ErrorCode::SUCCESS) {
			IO::Close(handle);
			return io_res;
		}
		if (info.type != IO::FileType::FILE) {
			IO::Close(handle);
			return ErrorCode::FILE_NOT_EXISTS;
		}
		size = info.size;

		void* buffer = malloc(size);
		if (!buffer) {
			IO::Close(handle);
			return ErrorCode::MEMORY_ALLOC_FAILED;
		}

		uint32_t readed = 0;
		bool eof = false;
		io_res = IO::Read(handle, buffer, size, readed, eof);

		if (io_res != ErrorCode::SUCCESS) {
			free(buffer);
			IO::Close(handle);
			return io_res;
		}

		reader->SetBuffer(buffer, readed);

		bool result = m_registry.DeserializeObject(type, object, *reader);

		reader->SetBuffer(nullptr, 0);
		free(buffer);
		IO::Close(handle);
		return result ? ErrorCode::SUCCESS : ErrorCode::OPERATION_FAILED;
	}








	IArchiveReader* SerializeManager::GetReader(void) {
		return m_reader;
	}

	IArchiveWriter* SerializeManager::GetWriter(void){
		return m_writer;
	}

}

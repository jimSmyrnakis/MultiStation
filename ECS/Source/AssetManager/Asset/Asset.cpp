#include "Asset.hpp"

namespace MultiStation {
	Asset::Asset(void) noexcept {
		type = std::string(StaticTypeName());
	}
	void Asset::SetUUID(UUID uuid) noexcept {
		this->uuid = uuid;
	}

	UUID Asset::GetUUID(void) const noexcept{
		return uuid;
	}

	void Asset::SetMetadata(std::shared_ptr<IMetadata>& metadata) noexcept {
		this->metadata = metadata;
	}

	std::shared_ptr<IMetadata> Asset::GetMetadata(void) noexcept{
		return metadata;
	}

	const std::string& Asset::GetType(void) const noexcept {
		
		return type;
	}


	const std::set<UUID>& Asset::GetDependencies(void) const noexcept {
		return dependencies;
	}

	const std::string& Asset::GetExt(void) const noexcept {
		return ext;
	}

	ErrorCode Asset::Initialize() noexcept {
		if (m_isInit)
			return ErrorCode::SUCCESS;

		const ErrorCode err = Init();
		if (err == ErrorCode::SUCCESS)
			m_isInit = true;
		return err;
	}

	ErrorCode Asset::Finilize() noexcept {
		if (!m_isInit)
			return ErrorCode::SUCCESS;

		const ErrorCode err = Fini();
		if (err == ErrorCode::SUCCESS)
			m_isInit = false;
		return err;
	}

	bool Asset::IsInitialized(void) const noexcept{
		return m_isInit;
	}




}

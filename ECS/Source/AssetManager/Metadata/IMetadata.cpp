#include "IMetadata.hpp"

namespace MultiStation {

	



	bool IMetadataSerializer::Serialize(void* ref, IArchiveWriter* archive) {
		if (!ref || !archive) {
			return false;
		}

		IMetadata* mt = static_cast<IMetadata*>(ref);


		return mt->Serialize(*archive);
	}

	bool IMetadataSerializer::Deserialize(void* ref, IArchiveReader* archive) {
		if (!ref || !archive) {
			return false;
		}

		IMetadata* mt = static_cast<IMetadata*>(ref);


		return mt->Deserialize(*archive);
	}


	IMetadataSerializer& IMetadataSerializer::GetInstance(void) noexcept {
		static IMetadataSerializer instance;
		return instance;
	}

}

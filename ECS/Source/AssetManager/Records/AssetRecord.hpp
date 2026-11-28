#pragma once
#include <Platform.hpp>
namespace MultiStation {
	
	enum class AccessState {
		EDITABLE, // the asset is editable and can be modified
		SOURCE_DEPENDENT, // the asset is dependent on a source file and cannot be modified directly
		FROZEN // the asset is frozen and cannot be modified
	};

	struct AssetRecord {
		std::string path; // the path to the asset file
		UUID		uuid; // the unique identifier for the asset
		std::string type; // the type of the asset (e.g., texture, model, sound)
		std::string metadata_path; // the path to the metadata file associated with the asset
		AccessState access_state; // the access state of the asset (editable, source dependent, or frozen)
	};

}

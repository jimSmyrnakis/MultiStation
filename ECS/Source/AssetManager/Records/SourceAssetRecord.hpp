#pragma once
#include <Platform.hpp>
#include <string>
namespace MultiStation {

	struct SourceAssetRecord {
		std::string key; // key used as identifier inside the source (like .fbx file may have a mesh called mesh/Wall)
		UUID asset_uuid; // the unique identifier for the asset
		UUID source_uuid; // the unique identifier for the source file
	};

}

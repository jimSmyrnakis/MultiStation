#pragma once
#include <Platform.hpp>

namespace MultiStation {
	struct SourceRecord {
		std::string path; // Original Source path file
		UUID		uuid; // UUID of the source
		std::string metadata_path; // Path of the source metadata 
	};
}

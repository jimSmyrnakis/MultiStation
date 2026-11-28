#include "../IOReq.hpp"
#include <filesystem>
namespace MultiStation {

	namespace IO {
#define fs std::filesystem

		static void FillEntryInfo(FileInfo& info,const std::string& path) {
			std::error_code ec;
			if (fs::is_regular_file(path , ec)) {
				info.type = FileType::FILE;
				info.size = fs::file_size(path);


			}
			else if (fs::is_directory(path, ec)) {
				info.type = FileType::DIR;
			}
			else if (fs::is_symlink(path, ec)) {
				info.type = FileType::LINK;
			}
			else {
				info.type = FileType::UNKNOWN;
				
			}


			fs::path pathe = path;
			if (pathe.has_extension())
				info.ext = pathe.extension().string();
			else
				info.ext = "";
			info.name = pathe.filename().string();
			info.path = pathe.parent_path().string();



		}

		static void FillEntry(DirectoryEntry& entry ,const std::string& path) {
			fs::path pathe = path;
			entry.parent_path = pathe.parent_path().string();
			FillEntryInfo(entry.info, path);
		}
		ErrorCode ReadDirReq(Request& req, Response& res) noexcept {
			std::error_code ec;
			res.dir.entries.clear();

			if (fs::is_directory(req.file_path, ec) == false) {
				return ErrorCode::OPERATION_FAILED;
			}
			fs::path path = req.file_path;

			fs::directory_iterator entries = fs::directory_iterator(path , ec);
			FillEntry(res.dir.this_entry, req.file_path);
			

			for (auto entry : entries) {
				DirectoryEntry my_entry;

				FillEntry(my_entry, entry.path().string());
				res.dir.entries.push_back(my_entry);
			}


			return ErrorCode::SUCCESS;;
		}

	}

}
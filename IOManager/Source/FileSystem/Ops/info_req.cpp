#include "../IOReq.hpp"
#include <filesystem>
namespace MultiStation {

	namespace IO {
		#define msfs std::filesystem
		ErrorCode InfoReq(Request& req, Response& res) noexcept {
			if (!msfs::exists(req.file_path)) {
				return ErrorCode::FILE_NOT_EXISTS;
			}
			
			if (msfs::is_regular_file(req.file_path)) {
				res.info.type = FileType::FILE;
				res.info.size = msfs::file_size(req.file_path);
				

			}
			else if (msfs::is_directory(req.file_path)) {
				res.info.type = FileType::DIR;
			}
			else if (msfs::is_symlink(req.file_path)) {
				res.info.type = FileType::LINK;
			}
			else {
				res.info.type = FileType::UNKNOWN;
				return ErrorCode::UNKNOWN_ERROR;
			}

			
			msfs::path path = req.file_path;
			if (path.has_extension())
				res.info.ext = path.extension().string();
			else
				res.info.ext = "";
			res.info.name = path.filename().string();
			res.info.path = path.string();
			res.info.parent = path.parent_path().string();
			

			return ErrorCode::SUCCESS;
		}

	}

}
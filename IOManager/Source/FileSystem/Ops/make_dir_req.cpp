#include "../IOReq.hpp"
#include <filesystem>
namespace MultiStation {
#define fs std::filesystem
	namespace IO {

		ErrorCode MakeDirReq(Request& req, Response& res) noexcept {

			fs::path path = req.file_path;

			std::error_code ec;

			if (fs::is_directory(path, ec)) {
				return ErrorCode::FILE_EXISTS;
			}

			fs::create_directory(path, ec);
			if (ec) {
				return ErrorCode::OPERATION_FAILED;
			}

			return ErrorCode::SUCCESS;
		}

	}

}
#include "../IOReq.hpp"
#include <filesystem>
namespace MultiStation {
#define fs std::filesystem
	namespace IO {

		ErrorCode RmveDirReq(Request& req, Response& res) noexcept {

			fs::path path = req.file_path;

			std::error_code ec;
			if (!fs::exists(path , ec)) {
				return ErrorCode::FILE_NOT_EXISTS;
			}

			if (!fs::is_directory(path , ec)) {
				return ErrorCode::OPERATION_FAILED;
			}

			fs::remove_all(path , ec);
			if (ec) {
				return ErrorCode::OPERATION_FAILED;
			}

			return ErrorCode::SUCCESS;
		}

	}

}
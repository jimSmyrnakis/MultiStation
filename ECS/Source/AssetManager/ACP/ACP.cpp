#include "ACP.hpp"
#include <IO.hpp>
#include <filesystem>
#include <unordered_map>
#include <string>
namespace MultiStation {

	ACP::ACP(
		AssetRepository& repo,
		SerializeManager& smanager,
		MetadataManager& mmanager,
		AssetStorage& storage
	) noexcept :
		m_repo(repo) , m_smanager(smanager) , m_mmanager(mmanager) , m_assetStorage(storage) {

		
	}










	ErrorCode ACP::Export( const IExporter::Input& in,
		DAG<IExporter::Output>& out) noexcept {
		
		// check exporter file
		
		const std::string& path = in.source_path;
		if (path.empty()) {
			return ErrorCode::BAD_PARAMS;
		}

		IO::FileInfo info;
		ErrorCode result = IO::Info(path, info);
		if (result != ErrorCode::SUCCESS) {
			return result;
		}

		if (info.type != IO::FileType::FILE) {
			return ErrorCode::FILE_NOT_EXISTS;
		}
		
		SourceRecord source_record;
		bool has_record = m_repo.FindSourceByPath(in.source_path, source_record);
		

		IExporter::Input input = in;
		input.ext = info.ext;

		for (const auto& exporter : m_registry.GetExporters()) {
			if (!exporter) continue;
			
			if (exporter->CanExport(input)) {

				// find metadata or create one if supported
				const std::string& metadata_type = exporter->SupportedMetadataType();
				input.metadata = m_mmanager.Create(metadata_type);
				if (input.metadata && has_record) {
					if (!m_mmanager.Load(source_record.metadata_path, input.metadata))
					{
						
						// if that fails too then later when error handling will be better 
						// we give the warning to the engine , now keep it secret :(
					}
				}
				
				// call the exporter to continue process
				ErrorCode err = exporter->Export(input, out) ;
				if (err != ErrorCode::SUCCESS)
					return err;

				// create the source on repo if not exist's
				if (has_record == false) {
					source_record.path = input.source_path;
					UUID uuid;
					source_record.uuid = uuid;
					source_record.metadata_path = input.source_path + std::to_string((uint64_t)uuid) + ".met";
					m_repo.CreateSource(source_record);
					// save metadata
					m_mmanager.Save(source_record.metadata_path, input.metadata);
				}

				return err;
			}
			
		}

		return ErrorCode::NOT_EXISTS;
	}












	ErrorCode ACP::Compile(const Compiler::Input& in, Compiler::Output& out) noexcept {
		if (!in.data ) {
			return ErrorCode::BAD_PARAMS;
		}
		ErrorCode err;
		// check if source exist's 
		SourceRecord source_record;
		if (!m_repo.FindSourceBy(in.source_uuid, source_record)) {
			return ErrorCode::BAD_ID;
		}
		IO::FileInfo source_info;
		ErrorCode result = IO::Info(source_record.path, source_info);
		if (result != ErrorCode::SUCCESS) {
			return result;
		}
		if (source_info.type != IO::FileType::FILE) {
			return ErrorCode::FILE_NOT_EXISTS;
		}

		// check if asset exists or not
		UUID asset_uuid;
		AssetRecord asset_record;
		SourceAssetRecord conn;
		bool has_asset = m_repo.FindAssetUUIDBy(in.source_uuid, in.key, asset_uuid);
		if (has_asset) {
			m_repo.FindAssetBy(asset_uuid, asset_record);
			
			
		} 
		// exist's or not we create the connection
		conn.key = in.key;
		conn.asset_uuid = asset_uuid;
		conn.source_uuid = in.source_uuid;
		
		
		Compiler::Input input = in;
		const std::string& IntermedeateType = in.data->GetType();
		for (const auto& compiler : m_registry.GetCompilers()) {
			if (compiler && compiler->GetSupportedIntermediateType() == IntermedeateType) {
				// find metadata or create one if supported
				Asset* asset;
				if (has_asset) {
					// load asset
					err =  m_assetStorage.Load(asset_record.uuid);
					asset = m_assetStorage.Get(asset_record.uuid);
					if (!asset)
						return ErrorCode::NOT_EXISTS;
				}
				else {
					// create asset
					m_assetStorage.Create(compiler->GetProducedAssetType() , asset_uuid);
					asset = m_assetStorage.Get(asset_uuid);
				}

				
				// execute compiler
				input.asset = asset;
				ErrorCode err = compiler->Compile(input, out);
				if (err != ErrorCode::SUCCESS) {
					return err;
				}
				

				// now update repo if asset not exist's
				if (!has_asset) {
					// if not exist's make the asset
					asset_record.access_state = AccessState::SOURCE_DEPENDENT;
					asset_record.uuid = asset_uuid;
					asset_record.type = compiler->GetProducedAssetType();
					asset_record.path =
						source_info.parent + "\\" +
						std::to_string(asset_record.uuid) +
						asset_record.type + "." +
						asset->GetExt();
					auto metadata = asset->GetMetadata();
					if (m_mmanager.HasRegister(asset->GetMetadataType())) {
						if (!metadata) {
							metadata = m_mmanager.Create(asset->GetMetadataType());
							asset->SetMetadata(metadata);
						}
							
						asset_record.metadata_path =
						source_info.parent + "\\" +
						asset_record.type +
						std::to_string(asset_record.uuid) +
						".meta";
						if (!m_mmanager.Save(asset_record.metadata_path, metadata)) {
							// if that fails too then later when error handling will be better 
							// we give the warning to the engine , now keep it secret :(
						}
					}

					m_repo.CreateAsset(asset_record);
					m_repo.CreateSourceAsset(conn);
					

				}


				m_assetStorage.Save(asset_uuid);
				
				return err;
			}
		}
		return ErrorCode::NOT_EXISTS;
	}


	ErrorCode ACP::Build(const std::string& path) noexcept {

		if (path.empty()) {
			return ErrorCode::BAD_PARAMS;
		}

		IO::FileInfo info;
		ErrorCode result = IO::Info(path, info);
		if (result != ErrorCode::SUCCESS) {
			return result;
		}

		if (info.type != IO::FileType::FILE) {
			return ErrorCode::FILE_NOT_EXISTS;
		}

		// Export
		IExporter::Input export_input;
		export_input.source_path = path;

		DAG<IExporter::Output> export_dag;
		ErrorCode err = Export(export_input, export_dag);
		if (err != ErrorCode::SUCCESS) {
			return err;
		}

		// Find the source record as you already do.
		SourceRecord source_record;
		if (!m_repo.FindSourceByPath(path, source_record)) {
			return ErrorCode::NOT_EXISTS;
		}

		const auto dependency_levels = export_dag.GetLeafLevels();

		for (size_t level = 0; level < dependency_levels.size(); ++level) {
			for (const auto& exported : dependency_levels.at(level)) {
				Compiler::Input input;
				Compiler::Output output;

				input.data = exported.data;
				input.key = exported.key;
				input.source_uuid = source_record.uuid;

				err = Compile(input, output);
				if (err != ErrorCode::SUCCESS) {
					return err;
				}

				// Save or otherwise retain output.asset when storage is ready.
			}
		}

		m_repo.Flush();
		return ErrorCode::SUCCESS;

	}
	

}

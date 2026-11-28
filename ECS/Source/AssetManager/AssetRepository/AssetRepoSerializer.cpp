#include "AssetRepository.hpp"

namespace MultiStation {

	bool AssetRepoSerializer::Serialize(void* ref, IArchiveWriter* archive) {
		if (!ref || !archive) {
			return false;
		}

		AssetRepository* repo = static_cast<AssetRepository*>(ref);

		return repo->Serialize(*archive);
	}

	bool AssetRepoSerializer::Deserialize(void* ref, IArchiveReader* archive) {
		if (!ref || !archive) {
			return false;
		}

		AssetRepository* repo = static_cast<AssetRepository*>(ref);

		return repo->Deserialize(*archive);
	}


	AssetRepoSerializer& AssetRepoSerializer::GetInstance(void) noexcept {
		static AssetRepoSerializer serializer;

		return serializer;
	}






	bool AssetRepository::Serialize(IArchiveWriter& writer) noexcept {

		// Save assets records

		auto& assets = m_assets;
		auto& sources = m_sources;
		auto& sa = m_sourceAssets;

		writer.BeginObject("Assets");
		{
			writer.WriteField("Count", (unsigned int)assets.size());
			unsigned int i = 0;
			for (auto& asset : assets) {
				AssetRecord& rec = asset.second;
				writer.BeginObject("Asset" + std::string(std::to_string(i)));
				writer.WriteField("uuid", std::to_string(rec.uuid));
				writer.WriteField("path", rec.path);
				writer.WriteField("type", rec.type);
				writer.WriteField("metadata path", rec.metadata_path);
				writer.WriteField("access state", static_cast<unsigned int>(rec.access_state));
				writer.EndObject();
				i++;

			}
		}
		writer.EndObject();


		// Save source records
		writer.BeginObject("Sources");
		{
			writer.WriteField("Count", (unsigned int)sources.size());
			unsigned int i = 0;
			for (auto& source : sources) {
				SourceRecord& rec = source.second;
				writer.BeginObject("Source" + std::string(std::to_string(i)));
				writer.WriteField("uuid", std::to_string(rec.uuid));
				writer.WriteField("path", rec.path);
				writer.WriteField("metadata path", rec.metadata_path);
				writer.EndObject();
				i++;

			}
		}
		writer.EndObject();


		// Save source records
		writer.BeginObject("SourcesAssets");
		{
			writer.WriteField("Count", (unsigned int)sa.size());
			unsigned int i = 0;
			for (auto& sourceAssets : sa) {
				
				
				std::vector<SourceAssetRecord>& vec = sourceAssets.second;
				writer.BeginObject("Source_Assets" + std::to_string(i));
				{
					writer.WriteField("Count", (unsigned int)vec.size());
					UUID group_uuid = sourceAssets.first;
					writer.WriteField("group uuid", std::to_string(group_uuid));
					unsigned int j = 0;
					for (auto& sourceAsset : vec) {

						writer.BeginObject("SourceAsset" + std::to_string(j));
						writer.WriteField("asset uuid", std::to_string(sourceAsset.asset_uuid));
						writer.WriteField("key", sourceAsset.key);
						writer.EndObject();
						j++;

					}
				}
				writer.EndObject();
				i++;

			}
		}
		writer.EndObject();


		return true;
	}

	bool AssetRepository::Deserialize(IArchiveReader& reader) noexcept {
		// Load assets records
		m_assets.clear();
		m_sources.clear();
		m_sourceAssets.clear();


		reader.BeginObject("Assets");
		{
			unsigned int size;
			reader.ReadField("Count", size);
			
			unsigned int i = 0;
			for (i = 0; i < size; i++) {
				AssetRecord rec ;
				reader.BeginObject("Asset" + std::string(std::to_string(i)));
				std::string uuid;
				reader.ReadField("uuid", uuid);rec.uuid = std::stoull(uuid);
				reader.ReadField("path", rec.path);
				reader.ReadField("type", rec.type);
				reader.ReadField("metadata path", rec.metadata_path);
				// Older repositories did not store access state. Their imported assets
				// default to SOURCE_DEPENDENT; new files preserve FROZEN across reloads.
				unsigned int state = static_cast<unsigned int>(AccessState::SOURCE_DEPENDENT);
				reader.ReadField("access state", state);
				if (state > static_cast<unsigned int>(AccessState::FROZEN)) return false;
				rec.access_state = static_cast<AccessState>(state);
				reader.EndObject();
				m_assets[rec.uuid] = rec;

			}
		}
		reader.EndObject();


		// Save source records
		reader.BeginObject("Sources");
		{
			unsigned int size;
			reader.ReadField("Count", size);

			unsigned int i = 0;
			for (i = 0; i < size; i++) {
				
				SourceRecord rec ;
				reader.BeginObject("Source" + std::string(std::to_string(i)));
				std::string uuid;
				reader.ReadField("uuid", uuid);rec.uuid = std::stoull(uuid);
				reader.ReadField("path", rec.path);
				reader.ReadField("metadata path", rec.metadata_path);
				reader.EndObject();
				m_sources[rec.uuid] = rec;

			}
		}
		reader.EndObject();


		// Save source records
		reader.BeginObject("SourcesAssets");
		{
			unsigned int sources_count;
			reader.ReadField("Count", sources_count);
			unsigned int i = 0;
			for (i = 0; i < sources_count; i++) {


				std::vector<SourceAssetRecord> vec;
				UUID group_uuid ;
				reader.BeginObject("Source_Assets" + std::to_string(i));
				{
					unsigned int assets_count;
					reader.ReadField("Count", assets_count);
					std::string uuid;
					reader.ReadField("group uuid", uuid);group_uuid = std::stoull(uuid);
					unsigned int j = 0;
					for (j = 0; j < assets_count; j++) {
						SourceAssetRecord rec;
						reader.BeginObject("SourceAsset" + std::to_string(j));
						reader.ReadField("asset uuid", uuid);rec.asset_uuid = std::stoull(uuid);
						reader.ReadField("key", rec.key);
						rec.source_uuid = group_uuid;
						reader.EndObject();
						vec.push_back(rec);

					}


				}
				reader.EndObject();
				m_sourceAssets[group_uuid] = vec;

			}
		}
		reader.EndObject();


		return true;
	}

}

#pragma once
#include "../Serialization/Manager/SerializeManager.hpp"
#include "Scene.hpp"
namespace MultiStation{

	class SceneSerializer : public ISerialize {

	public:
		
		SceneSerializer(SerializeManager& registry);

		bool Serialize(void* ref , IArchiveWriter* archive) override;
		bool Deserialize(void* ref , IArchiveReader* archive) override;

	private:
		SerializeManager& m_manager;
	};

}

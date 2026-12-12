#pragma once
#include <Media.hpp>
#include <ECS.hpp>
namespace MultiStation {

	class AssetInspector : public IDrawable {

	public:
		AssetInspector(EngineContext& ctx) noexcept;

		void Draw(void) noexcept override;

		void InspectAsset(UUID asset) noexcept;

		void DisableInspection(void) noexcept;



	private:
		UUID m_inspectedAsset;
		bool m_inspects = false;
		EngineContext& m_ctx;
	};

}

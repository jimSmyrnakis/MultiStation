#pragma once
#include <ECS.hpp>
namespace MultiStation {

	class AssetSystem : public ISystem {
	public:
		AssetSystem(EngineContext& context) noexcept;

		virtual ~AssetSystem(void) noexcept = default;


		virtual void OnAttach(void) noexcept override;

		


		virtual void OnDettach(void) noexcept override;

	private:

		EngineContext& m_context;

	};

}
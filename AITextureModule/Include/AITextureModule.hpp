#pragma once

#include <ECS.hpp>
#include <memory>

namespace MultiStation {
    class AITextureSystem;
    class AITextureView;
    class AITextureInputLayer;

    /// Image importing, painting, and asset browsing module.
    class AITextureModule final : public ISystemModule {
    public:
        AITextureModule() noexcept;
        ~AITextureModule() noexcept override;
        void Init(EngineContext& context) noexcept override;
        void Fini(EngineContext& context) noexcept override;
        ISystem& GetSystem() noexcept override;
    private:
        std::unique_ptr<AITextureSystem> m_system;
        std::unique_ptr<AITextureView> m_view;
        std::unique_ptr<AITextureInputLayer> m_input;
    };
}

#include "../Include/AITextureModule.hpp"
#include "TextureSystem.hpp"
#include "ImagePipeline.hpp"

namespace MultiStation {
    AITextureModule::AITextureModule() noexcept = default;
    AITextureModule::~AITextureModule() noexcept = default;
    void AITextureModule::Init(EngineContext& context) noexcept {
        AssetManager& assets = context.GetAssetManager();
        assets.RegisterAsset<AITextureAsset>();
        assets.RegisterExporter<AITextureExporter>();
        assets.RegisterCompiler<AITextureCompiler>();
        m_system = std::make_unique<AITextureSystem>(context);
        m_view = std::make_unique<AITextureView>(*m_system);
        m_input = std::make_unique<AITextureInputLayer>(*m_system);
        Editor::AddDrawable(m_view.get());
        Application::Get().PushLayer(m_input.get());
    }
    void AITextureModule::Fini(EngineContext&) noexcept {
        if (m_input) Application::Get().PopLayer(m_input.get());
        if (m_view) Editor::RemoveDrawable(m_view.get());
        m_input.reset(); m_view.reset(); m_system.reset();
    }
    ISystem& AITextureModule::GetSystem() noexcept { return *m_system; }
}

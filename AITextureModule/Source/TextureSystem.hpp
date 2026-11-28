#pragma once
#include "TextureAsset.hpp"
#include <Application.hpp>
#include <ImGui.hpp>
#include <optional>
#include <string>
#include <vector>

namespace MultiStation {
    class AITextureSystem final : public ISystem {
    public:
        explicit AITextureSystem(EngineContext& context) noexcept;
        ~AITextureSystem() override;
        void OnUpdate(float dt) noexcept override;
        void OnDettach() noexcept override;
        void OnMouseEvent(Event& event) noexcept;
        void DrawViewport();
        void DrawBrowser();
    private:
        struct Stroke { float ax, ay, bx, by; };
        struct Entry { UUID id; std::string name; };
        AITextureAsset* Selected() noexcept;
        bool Select(UUID id);
        void Import();
        void ScanDirectory();
        void QueuePoint(float x, float y, bool first);
        bool EnsureGraphics(AITextureAsset& asset);
        bool Paint(AITextureAsset& asset, const Stroke& stroke);
        void ReleaseGraphics() noexcept;

        EngineContext& m_context;
        std::optional<UUID> m_selected;
        std::vector<Entry> m_entries;
        std::vector<Stroke> m_strokes;
        char m_sourcePath[1024]{};
        char m_directory[1024] = ".";
        char m_uuidText[32]{};
        std::string m_status;
        ImVec2 m_min{}, m_max{};
        bool m_canvasVisible = false, m_mouseDown = false, m_hasPrevious = false;
        float m_prevX = 0, m_prevY = 0, m_mouseX = 0, m_mouseY = 0;
        float m_brushSize = 5.0f;
        float m_color[4] = {1, 0, 0, 1};
        unsigned int m_texture = 0, m_target = 0, m_framebuffer = 0, m_program = 0, m_vao = 0;
        uint32_t m_width = 0, m_height = 0;
        bool m_dirty = false;
    };

    class AITextureView final : public IDrawable {
    public:
        explicit AITextureView(AITextureSystem& system) : m_system(system) {}
        void Draw() override { m_system.DrawBrowser(); m_system.DrawViewport(); }
    private:
        AITextureSystem& m_system;
    };

    class AITextureInputLayer final : public Layer {
    public:
        explicit AITextureInputLayer(AITextureSystem& system)
            : Layer("AITexture input"), m_system(system) {}
        void OnEvent(Event& event) noexcept override { m_system.OnMouseEvent(event); }
    private:
        AITextureSystem& m_system;
    };
}

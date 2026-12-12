#include "TextureSystem.hpp"

#include <GLAD.hpp>
#include <IO.hpp>
#include <algorithm>
#include <charconv>
#include <cstring>

namespace MultiStation {
    namespace {
        GLuint CompileShader(GLenum type, const char* source) {
            GLuint shader = glCreateShader(type);
            glShaderSource(shader, 1, &source, nullptr); glCompileShader(shader);
            GLint ok = 0; glGetShaderiv(shader, GL_COMPILE_STATUS, &ok);
            if (!ok) { glDeleteShader(shader); return 0; }
            return shader;
        }
        GLuint MakeProgram() {
            const char* vertex = R"(#version 410 core
                out vec2 uv;
                void main() {
                    vec2 p = vec2((gl_VertexID << 1) & 2, gl_VertexID & 2);
                    uv = p;
                    gl_Position = vec4(p * 2.0 - 1.0, 0.0, 1.0);
                })";
            const char* fragment = R"(#version 410 core
                in vec2 uv;
                out vec4 result;
                uniform sampler2D sourceImage;
                uniform vec2 pointA;
                uniform vec2 pointB;
                uniform vec2 imageSize;
                uniform float radius;
                uniform vec4 brushColor;
                void main() {
                    vec2 p = uv * imageSize;
                    vec2 a = pointA * imageSize;
                    vec2 b = pointB * imageSize;
                    vec2 d = b - a;
                    float t = clamp(dot(p - a, d) / max(dot(d, d), 0.000001), 0.0, 1.0);
                    vec4 original = texture(sourceImage, uv);
                    float mask = 1.0 - smoothstep(max(radius - 0.5, 0.0), radius + 0.5, length(p - (a + t * d)));
                    result = mix(original, brushColor, mask * brushColor.a);
                })";
            GLuint vs = CompileShader(GL_VERTEX_SHADER, vertex);
            GLuint fs = CompileShader(GL_FRAGMENT_SHADER, fragment);
            if (!vs || !fs) { if (vs) glDeleteShader(vs); if (fs) glDeleteShader(fs); return 0; }
            GLuint program = glCreateProgram(); glAttachShader(program, vs); glAttachShader(program, fs);
            glLinkProgram(program); glDeleteShader(vs); glDeleteShader(fs);
            GLint ok = 0; glGetProgramiv(program, GL_LINK_STATUS, &ok);
            if (!ok) { glDeleteProgram(program); return 0; }
            return program;
        }
        bool ParseID(const std::string& text, UUID& id) {
            uint64_t value = 0;
            auto result = std::from_chars(text.data(), text.data() + text.size(), value);
            if (text.empty() || result.ec != std::errc() || result.ptr != text.data() + text.size()) return false;
            id = UUID(value); return true;
        }
    }
    AITextureSystem::AITextureSystem(EngineContext& context) noexcept : m_context(context) {
        SetName("AI Texture");
    }
    AITextureSystem::~AITextureSystem() { ReleaseGraphics(); }
    void AITextureSystem::OnUpdate(float dt) noexcept {
        m_projectRefreshTimer -= dt;
        if (m_projectRefreshTimer <= 0.0f) {
            RefreshProjectScenes();
            m_projectRefreshTimer = 1.0f;
        }
    }
    void AITextureSystem::RefreshProjectScenes() {
        std::vector<SceneRecord> scenes;
        std::string error;
        
            m_projectScenes.clear();
            m_projectStatus = error;
        
    }
    void AITextureSystem::OnDettach() noexcept { ReleaseGraphics(); }
    AITextureAsset* AITextureSystem::Selected() noexcept {
        if (!m_selected) return nullptr;
        Asset* asset = m_context.GetAssetManager().Get(*m_selected).Get();
        return dynamic_cast<AITextureAsset*>(asset);
    }
    bool AITextureSystem::Select(UUID id) {
        auto& assets = m_context.GetAssetManager();
        if (assets.Load(id) != ErrorCode::SUCCESS) { m_status = "Could not load the asset."; return false; }
        if (!dynamic_cast<AITextureAsset*>(assets.Get(id).Get())) {
            m_status = "The selected asset is not an AI texture."; return false;
        }
        m_selected = id; m_strokes.clear(); m_hasPrevious = false; m_dirty = false;
        ReleaseGraphics();
        m_status = "Texture loaded.";
        return true;
    }
    void AITextureSystem::Import() {
        auto& assets = m_context.GetAssetManager();
        std::string path = m_sourcePath;
        IO::FileInfo sourceInfo{};
        if (IO::Info(path, sourceInfo) == ErrorCode::SUCCESS && sourceInfo.parent.empty())
            path = ".\\" + path;
        const ErrorCode err = assets.Build(path);
        if (err != ErrorCode::SUCCESS) { m_status = "Import failed (error " + std::to_string(err) + ")."; return; }
        SourceRecord source;
        UUID id(0);
        if (!assets.GetRepo().FindSourceByPath(path, source)
            || !assets.GetRepo().FindAssetUUIDBy(source.uuid, "image", id)) {
            m_status = "Import did not produce an image asset."; return;
        }
        Select(id);
    }
    void AITextureSystem::QueuePoint(float x, float y, bool first) {
        if (!m_canvasVisible || m_max.x <= m_min.x || m_max.y <= m_min.y
            || x < m_min.x || x >= m_max.x || y < m_min.y || y >= m_max.y) {
            m_hasPrevious = false; return;
        }
        const float u = (x - m_min.x) / (m_max.x - m_min.x);
        const float v = (y - m_min.y) / (m_max.y - m_min.y);
        if (first || !m_hasPrevious) { m_prevX = u; m_prevY = v; }
        m_strokes.push_back({m_prevX, m_prevY, u, v});
        m_prevX = u; m_prevY = v; m_hasPrevious = true;
    }
    void AITextureSystem::OnMouseEvent(Event& event) noexcept {
        // Application mouse events use main-window coordinates; ImGui image bounds are screen coordinates.
        const ImVec2 origin = ImGui::GetMainViewport()->Pos;
        if (event.GetEventType() == EventType::MouseMoved) {
            const auto& move = static_cast<const MouseMovedEvent&>(event);
            m_mouseX = move.GetX() + origin.x; m_mouseY = move.GetY() + origin.y;
            if (m_mouseDown) QueuePoint(m_mouseX, m_mouseY, false);
        } else if (event.GetEventType() == EventType::MouseButtonPressed) {
            const auto& button = static_cast<const MouseButtonPressedEvent&>(event);
            if (button.GetMouseButton() == MS_MOUSE_BUTTON_RIGHT) {
                m_mouseX = Input::GetMouseX() + origin.x; m_mouseY = Input::GetMouseY() + origin.y;
                m_mouseDown = true; QueuePoint(m_mouseX, m_mouseY, true);
            }
        } else if (event.GetEventType() == EventType::MouseButtonReleased) {
            const auto& button = static_cast<const MouseButtonReleasedEvent&>(event);
            if (button.GetMouseButton() == MS_MOUSE_BUTTON_RIGHT) {
                m_mouseDown = false; m_hasPrevious = false;
            }
        }
    }
    void AITextureSystem::ReleaseGraphics() noexcept {
        if (m_program) glDeleteProgram(m_program);
        if (m_vao) glDeleteVertexArrays(1, &m_vao);
        if (m_framebuffer) glDeleteFramebuffers(1, &m_framebuffer);
        if (m_texture) glDeleteTextures(1, &m_texture);
        if (m_target) glDeleteTextures(1, &m_target);
        m_program = m_vao = m_framebuffer = m_texture = m_target = 0;
        m_width = m_height = 0;
    }
    bool AITextureSystem::EnsureGraphics(AITextureAsset& asset) {
        if (m_texture && m_width == asset.Width() && m_height == asset.Height()) return true;
        ReleaseGraphics();
        if (!asset.Width() || !asset.Height() || asset.Pixels().empty()) return false;
        GLint maxSize = 0, previous = 0; glGetIntegerv(GL_MAX_TEXTURE_SIZE, &maxSize);
        if (asset.Width() > static_cast<uint32_t>(maxSize) || asset.Height() > static_cast<uint32_t>(maxSize)) return false;
        m_program = MakeProgram();
        if (!m_program) return false;
        glGetIntegerv(GL_TEXTURE_BINDING_2D, &previous);
        GLuint textures[2]{}; glGenTextures(2, textures); m_texture = textures[0]; m_target = textures[1];
        for (int i = 0; i < 2; ++i) {
            glBindTexture(GL_TEXTURE_2D, textures[i]);
            glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
            glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
            glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
            glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
            glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA8, asset.Width(), asset.Height(), 0, GL_RGBA,
                GL_UNSIGNED_BYTE, i == 0 ? asset.Pixels().data() : nullptr);
        }
        glBindTexture(GL_TEXTURE_2D, previous);
        glGenFramebuffers(1, &m_framebuffer); glGenVertexArrays(1, &m_vao);
        m_width = asset.Width(); m_height = asset.Height();
        return m_texture && m_target && m_framebuffer && m_vao;
    }
    bool AITextureSystem::Paint(AITextureAsset& asset, const Stroke& stroke) {
        GLint framebuffer, program, vao, active, binding, viewport[4];
        glGetIntegerv(GL_DRAW_FRAMEBUFFER_BINDING, &framebuffer);
        GLint readFramebuffer = 0; glGetIntegerv(GL_READ_FRAMEBUFFER_BINDING, &readFramebuffer);
        glGetIntegerv(GL_CURRENT_PROGRAM, &program); glGetIntegerv(GL_VERTEX_ARRAY_BINDING, &vao);
        glGetIntegerv(GL_ACTIVE_TEXTURE, &active); glGetIntegerv(GL_VIEWPORT, viewport);
        glActiveTexture(GL_TEXTURE0); glGetIntegerv(GL_TEXTURE_BINDING_2D, &binding);
        const GLboolean blend = glIsEnabled(GL_BLEND), depth = glIsEnabled(GL_DEPTH_TEST),
            scissor = glIsEnabled(GL_SCISSOR_TEST), cull = glIsEnabled(GL_CULL_FACE);
        glDisable(GL_BLEND); glDisable(GL_DEPTH_TEST); glDisable(GL_SCISSOR_TEST); glDisable(GL_CULL_FACE);
        glBindFramebuffer(GL_FRAMEBUFFER, m_framebuffer);
        glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, m_target, 0);
        bool ok = glCheckFramebufferStatus(GL_FRAMEBUFFER) == GL_FRAMEBUFFER_COMPLETE;
        std::vector<uint8_t> pixels;
        if (ok) {
            glViewport(0, 0, m_width, m_height); glUseProgram(m_program); glBindVertexArray(m_vao);
            glBindTexture(GL_TEXTURE_2D, m_texture);
            glUniform1i(glGetUniformLocation(m_program, "sourceImage"), 0);
            glUniform2f(glGetUniformLocation(m_program, "pointA"), stroke.ax, stroke.ay);
            glUniform2f(glGetUniformLocation(m_program, "pointB"), stroke.bx, stroke.by);
            glUniform2f(glGetUniformLocation(m_program, "imageSize"), float(m_width), float(m_height));
            glUniform1f(glGetUniformLocation(m_program, "radius"), m_brushSize);
            glUniform4fv(glGetUniformLocation(m_program, "brushColor"), 1, m_color);
            glDrawArrays(GL_TRIANGLES, 0, 3);
            pixels.resize(size_t(m_width) * m_height * 4);
            glReadPixels(0, 0, m_width, m_height, GL_RGBA, GL_UNSIGNED_BYTE, pixels.data());
            ok = asset.SetPixels(m_width, m_height, pixels);
            if (ok) { std::swap(m_texture, m_target); m_dirty = true; }
        }
        glBindFramebuffer(GL_DRAW_FRAMEBUFFER, framebuffer); glBindFramebuffer(GL_READ_FRAMEBUFFER, readFramebuffer);
        glViewport(viewport[0], viewport[1], viewport[2], viewport[3]);
        glUseProgram(program); glBindVertexArray(vao); glBindTexture(GL_TEXTURE_2D, binding); glActiveTexture(active);
        if (blend) glEnable(GL_BLEND); if (depth) glEnable(GL_DEPTH_TEST);
        if (scissor) glEnable(GL_SCISSOR_TEST); if (cull) glEnable(GL_CULL_FACE);
        return ok;
    }
    void AITextureSystem::DrawBrowser() {
        ImGui::Begin("AI Texture Assets");
        ImGui::InputText("Image file", m_sourcePath, sizeof(m_sourcePath));
        if (ImGui::Button("Import image")) Import();
        ImGui::Separator();
        ImGui::TextUnformatted("Project asset repository");
        auto& repo = m_context.GetAssetManager().GetRepo();
        for (const UUID& id : repo.FindAllAssets()) {
            AssetRecord record;
            if (!repo.FindAssetBy(id, record)) continue;
            const std::string uuid = std::to_string(static_cast<uint64_t>(id));
            ImGui::PushID(uuid.c_str());
            const std::string label = record.type + " (" + uuid + ")";
            const bool texture = record.type == AITextureAsset::StaticTypeName();
            if (ImGui::Selectable(label.c_str(), m_selected && *m_selected == id)) {
                if (texture) Select(id);
                else m_status = "Only AI texture assets can be opened in this viewport.";
            }
            if (ImGui::IsItemHovered()) ImGui::SetTooltip("%s", record.path.c_str());
            ImGui::PopID();
        }
        ImGui::InputText("Asset UUID", m_uuidText, sizeof(m_uuidText));
        if (ImGui::Button("Open UUID")) {
            UUID id(0);
            if (ParseID(m_uuidText, id)) Select(id); else m_status = "Invalid UUID.";
        }
        ImGui::Separator();
        ImGui::ColorEdit4("Brush color", m_color);
        ImGui::SliderFloat("Brush radius (pixels)", &m_brushSize, 1.0f, 100.0f);
        if (m_selected && ImGui::Button("Save changes")) {
            const ErrorCode err = m_context.GetAssetManager().Save(*m_selected);
            if (err == ErrorCode::SUCCESS) { m_context.GetAssetManager().GetRepo().Flush(); m_dirty = false; m_status = "Saved."; }
            else m_status = "Save failed (error " + std::to_string(err) + ").";
        }
        if (m_selected) ImGui::Text("UUID: %llu%s", static_cast<unsigned long long>(static_cast<uint64_t>(*m_selected)), m_dirty ? " (modified)" : "");
        ImGui::TextWrapped("%s", m_status.c_str());
        ImGui::End();
    }
    void AITextureSystem::DrawScenes() {
        ImGui::Begin("Project Scenes");
        if (ImGui::InputText("Project file", m_projectPath, sizeof(m_projectPath)))
            m_projectRefreshTimer = 0.0f;
        if (ImGui::Button("Refresh project scenes")) RefreshProjectScenes();
        ImGui::TextUnformatted("Saved project scene records:");
        if (m_projectScenes.empty() && m_projectStatus.empty())
            ImGui::TextUnformatted("No recorded scenes.");
        for (const SceneRecord& record : m_projectScenes) {
            const std::string text = std::to_string(static_cast<uint64_t>(record.sceneID));
            const bool runtimeKnown = m_context.GetSceneManager().HasScene(record.sceneID);
            const std::string label = text + (runtimeKnown ? "  [known to scene manager]" : "  [not in scene manager]");
            if (ImGui::Selectable(label.c_str())) strncpy_s(m_sceneUUIDText, text.c_str(), _TRUNCATE);
            if (ImGui::IsItemHovered()) ImGui::SetTooltip("%s", record.path.c_str());
        }
        if (!m_projectStatus.empty()) ImGui::TextWrapped("%s", m_projectStatus.c_str());
        ImGui::Separator();
        if ( ImGui::Button("Create scene")) {
            UUID id = m_context.GetSceneManager().CreateScene();
            m_requestedScenes.push_back(id);
            const std::string text = std::to_string(static_cast<uint64_t>(id));
            strncpy_s(m_sceneUUIDText, text.c_str(), _TRUNCATE);
            m_sceneStatus = "Scene creation requested. The engine processes requests after update.";
        }
        ImGui::TextUnformatted("Scene UUID");
        ImGui::SameLine();
        ImGui::SetNextItemWidth(220.0f);
        ImGui::InputText("##sceneUUID", m_sceneUUIDText, sizeof(m_sceneUUIDText));
        UUID selected(0);
        const bool valid = ParseID(m_sceneUUIDText, selected);
        if (ImGui::Button("Activate")) {
            if (!valid)
                m_sceneStatus = "Enter a valid scene UUID.";
            else
                m_sceneStatus = m_context.GetSceneManager().Activate(selected)
                    ? "Activation requested." : "Scene was not found.";
        }
        ImGui::SameLine();
        if (ImGui::Button("Save scene")) {
            m_sceneStatus = valid && m_context.GetSceneManager().Save(selected)
                ? "Save requested." : "Scene was not found or the UUID is invalid.";
        }
        Scene* active = m_context.GetSceneManager().GetCurrentScene() ;
        if (active)
            ImGui::Text("Active scene object UUID: %llu",
                static_cast<unsigned long long>(static_cast<uint64_t>(active->GetUUID())));
        else
            ImGui::TextUnformatted("No active scene.");
        if (!m_requestedScenes.empty()) {
            bool heading = false;
            for (UUID id : m_requestedScenes) {
                const bool recorded = std::any_of(m_projectScenes.begin(), m_projectScenes.end(),
                    [id](const SceneRecord& record) { return record.sceneID == id; });
                if (recorded) continue;
                if (!heading) { ImGui::TextUnformatted("Not yet recorded:"); heading = true; }
                const std::string text = std::to_string(static_cast<uint64_t>(id));
                if (ImGui::Selectable(text.c_str())) strncpy_s(m_sceneUUIDText, text.c_str(), _TRUNCATE);
            }
        }
        ImGui::TextWrapped("%s", m_sceneStatus.c_str());
        ImGui::End();
    }
    void AITextureSystem::DrawViewport() {
        m_canvasVisible = false;
        ImGui::Begin("AI Texture Viewport");
        AITextureAsset* asset = Selected();
        if (!asset) { m_strokes.clear(); ImGui::TextUnformatted("Select or import a texture."); ImGui::End(); return; }
        if (!EnsureGraphics(*asset)) { m_strokes.clear(); ImGui::TextUnformatted("Could not create OpenGL texture or brush shader."); ImGui::End(); return; }
        for (const Stroke& stroke : m_strokes) if (!Paint(*asset, stroke)) { m_status = "Could not paint the texture."; break; }
        m_strokes.clear();
        ImVec2 available = ImGui::GetContentRegionAvail();
        if (available.x <= 0 || available.y <= 0) { ImGui::End(); return; }
        const float scale = (std::min)(available.x / float(m_width), available.y / float(m_height));
        const ImVec2 size(float(m_width) * scale, float(m_height) * scale);
        ImGui::Image((ImTextureID)(intptr_t)m_texture, size, ImVec2(0, 0), ImVec2(1, 1));
        m_min = ImGui::GetItemRectMin(); m_max = ImGui::GetItemRectMax();
        m_canvasVisible = ImGui::IsItemHovered(ImGuiHoveredFlags_AllowWhenBlockedByActiveItem);
        ImGui::End();
    }
}

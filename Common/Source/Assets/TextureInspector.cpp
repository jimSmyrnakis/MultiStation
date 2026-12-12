#include "Texture.hpp"
#include <ImGui.hpp>
#include <Media.hpp>
namespace MultiStation {

    const char* vertex_shader = R"(
#version 330 core

layout(location = 0) in vec3 a_Position;
layout(location = 1) in vec2 a_UV;

out vec2 v_UV;

void main()
{
    v_UV = a_UV;
    gl_Position = vec4(a_Position, 1.0);
}
)";

    const char* fragment_shader = R"(
#version 330 core

in vec2 v_UV;

uniform sampler2D u_Texture;

out vec4 FragColor;

void main()
{
    FragColor = texture(u_Texture, v_UV);
}
)";

    static float vertices[] = {
        // Position (XYZ)       // UV
        -1.0f, -1.0f, 0.0f,     0.0f, 0.0f, // Bottom Left
         1.0f, -1.0f, 0.0f,     1.0f, 0.0f, // Bottom Right
         1.0f,  1.0f, 0.0f,     1.0f, 1.0f, // Top Right
        -1.0f,  1.0f, 0.0f,     0.0f, 1.0f  // Top Left
    };

    static uint32_t indices[] = {
        0, 1, 2,
        2, 3, 0
    };

    static bool is_init = false;

    VBuffer* verts = nullptr;
    Shader* shader = nullptr;
    FBuffer* frame_buffer = nullptr;
    VShader* vert_shader = nullptr;
    FShader* frag_shader = nullptr;
    static void init(void) {
        if (is_init) return;
        is_init = true;
        VertexAttribute positions(
            ShaderDataType::VEC3F,
            false,  // Normalized
            true    // Packed
        );

        VertexAttribute uvs(
            ShaderDataType::VEC2F,
            false,  // Normalized
            true    // Packed
        );

        VertexLayout layout;

        layout.AddAttribute(positions);
        layout.AddAttribute(uvs);


        IBufferAttrib index_attrs;
        index_attrs.Signed = false;
        index_attrs.TypeSize = sizeof(uint32_t);
        index_attrs.Count = 6;


        verts = new VBuffer();
        verts->SetLayout(layout);
        verts->SetData(vertices , sizeof(vertices) , 0);
        verts->SetIndexBuffer(indices, index_attrs);

        vert_shader = new VShader(vertex_shader);

        frag_shader = new FShader(fragment_shader);

        shader = new Shader(*vert_shader, *frag_shader);
        
        frame_buffer = new FBuffer({}, {}, 1, FBuffer::OffScreen);

    }

	void TextureInspector::DrawElement(void* data) {
        if (!data)
            return;

        Texture* texture = static_cast<Texture*>(data);

        if (ImGui::BeginChild(
            "##TextureViewport",
            ImVec2(0.0f, 256.0f),
            ImGuiChildFlags_Borders,
            ImGuiWindowFlags_NoScrollbar |
            ImGuiWindowFlags_NoScrollWithMouse))
        {
            const ImVec2 position = ImGui::GetCursorScreenPos();
            const ImVec2 size = ImGui::GetContentRegionAvail();

            
           init();
            DrawParams params;
            params.Count = sizeof(indices) / sizeof(indices[0]);;
            params.VertexBuffers = verts;
            params.VBCount = 1;
            params.Start = 0;
            params.FrameBuffer = frame_buffer;
            UBuffer* uniforms = shader->GetUniforms();
            int* texture_id = (int*) uniforms->GetUniformPointerByName("u_Texture");
            *texture_id = texture->m_graphicsTexture.GetUnit();
            texture->m_graphicsTexture.Bind();
            shader->Bind();
            Commands::Draw(DrawMode::TRIANGLES, params);
            
            ImTextureID handle =
                (ImTextureID)(intptr_t)frame_buffer->GetColorBuffer(0)->GetId();

            ImGui::Image(
                handle,
                size,
                ImVec2(0.0f, 1.0f),
                ImVec2(1.0f, 0.0f)
            );


        }

        ImGui::EndChild();
	}

}

#include "../mspch.hpp"
#include "Renderer3DDS.hpp"
#include <GLAD.hpp>
#include <Common.hpp>
#include <GLM.hpp>
#include "../Globals.hpp"
namespace MultiStation {

    Renderer3DDS::Renderer3DDS(EngineContext& context) noexcept : ISystem(), m_context(context) {

    }



    // Vertex Shader
    const char* vertexShaderSource = R"(
#version 330 core
layout (location = 0) in vec3 aPos;
uniform mat4 model;
uniform mat4 viewProjection;
out vec3 localPosition;

void main()
{
    localPosition = aPos;
    gl_Position = viewProjection * model * vec4(aPos, 1.0);
}
)";

    // Fragment Shader
    const char* fragmentShaderSource = R"(
#version 330 core
out vec4 FragColor;
in vec3 localPosition;

void main()
{
    // Flat face normals mapped from [-1, 1] to RGB [0, 1].
    vec3 normal = normalize(cross(dFdx(localPosition), dFdy(localPosition)));
    vec3 faceColor = normal * 0.5 + 0.5;
    // The second-largest coordinate reaches 0.5 at a square face's border.
    // This avoids drawing the diagonal between the two triangles of a face.
    vec3 p = abs(localPosition);
    float edgeCoordinate = max(min(p.x, p.y), min(max(p.x, p.y), p.z));
    float width = max(fwidth(edgeCoordinate), 0.0001);
    float edge = smoothstep(0.5 - 1.5 * width, 0.5, edgeCoordinate);
    FragColor = vec4(mix(faceColor, vec3(0.04), edge), 1.0);
}
)";
    unsigned int vertexShader = 0;
    unsigned int fragmentShader = 0;
    unsigned int shaderProgram = 0;
    // Unit cube: six faces, two triangles per face, centered on the entity.
    float vertices[] = {
        -0.5f,-0.5f, 0.5f,  0.5f,-0.5f, 0.5f,  0.5f, 0.5f, 0.5f,
         0.5f, 0.5f, 0.5f, -0.5f, 0.5f, 0.5f, -0.5f,-0.5f, 0.5f,
         0.5f,-0.5f,-0.5f, -0.5f,-0.5f,-0.5f, -0.5f, 0.5f,-0.5f,
        -0.5f, 0.5f,-0.5f,  0.5f, 0.5f,-0.5f,  0.5f,-0.5f,-0.5f,
        -0.5f,-0.5f,-0.5f, -0.5f,-0.5f, 0.5f, -0.5f, 0.5f, 0.5f,
        -0.5f, 0.5f, 0.5f, -0.5f, 0.5f,-0.5f, -0.5f,-0.5f,-0.5f,
         0.5f,-0.5f, 0.5f,  0.5f,-0.5f,-0.5f,  0.5f, 0.5f,-0.5f,
         0.5f, 0.5f,-0.5f,  0.5f, 0.5f, 0.5f,  0.5f,-0.5f, 0.5f,
        -0.5f, 0.5f, 0.5f,  0.5f, 0.5f, 0.5f,  0.5f, 0.5f,-0.5f,
         0.5f, 0.5f,-0.5f, -0.5f, 0.5f,-0.5f, -0.5f, 0.5f, 0.5f,
        -0.5f,-0.5f,-0.5f,  0.5f,-0.5f,-0.5f,  0.5f,-0.5f, 0.5f,
         0.5f,-0.5f, 0.5f, -0.5f,-0.5f, 0.5f, -0.5f,-0.5f,-0.5f
    };
    unsigned int VAO, VBO;
    

    unsigned int FBO = 0;
    
    unsigned int RBO = 0; // depth-stencil (optional αλλά καλό)
    ImVec2 lastViewportSize = { 0, 0 };
	
	/**
		 * @brief Callback that happens once the system is inserted
		 * at the start of the application
		 *
		 */
	void Renderer3DDS::OnAttach(void) noexcept {
        MS_INFO("Renderer on attached ");
        // Compile Vertex Shader
        vertexShader = glCreateShader(GL_VERTEX_SHADER);
        glShaderSource(vertexShader, 1, &vertexShaderSource, NULL);
        glCompileShader(vertexShader);

        // Compile Fragment Shader
        fragmentShader = glCreateShader(GL_FRAGMENT_SHADER);
        glShaderSource(fragmentShader, 1, &fragmentShaderSource, NULL);
        glCompileShader(fragmentShader);

        // Shader Program
        shaderProgram = glCreateProgram();
        glAttachShader(shaderProgram, vertexShader);
        glAttachShader(shaderProgram, fragmentShader);
        glLinkProgram(shaderProgram);

        glDeleteShader(vertexShader);
        glDeleteShader(fragmentShader);


        glGenVertexArrays(1, &VAO);
        glGenBuffers(1, &VBO);

        glBindVertexArray(VAO);

        glBindBuffer(GL_ARRAY_BUFFER, VBO);
        glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);

        glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0);
        glEnableVertexAttribArray(0);


        glGenFramebuffers(1, &FBO);
        glBindFramebuffer(GL_FRAMEBUFFER, FBO);

        // Color texture
        glGenTextures(1, &colorTexture);
        glBindTexture(GL_TEXTURE_2D, colorTexture);
        glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, 800, 600, 0, GL_RGB, GL_UNSIGNED_BYTE, NULL);

        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

        glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, colorTexture, 0);

        // Depth + stencil (important για future)
        glGenRenderbuffers(1, &RBO);
        glBindRenderbuffer(GL_RENDERBUFFER, RBO);
        glRenderbufferStorage(GL_RENDERBUFFER, GL_DEPTH24_STENCIL8, 800, 600);
        glFramebufferRenderbuffer(GL_FRAMEBUFFER, GL_DEPTH_STENCIL_ATTACHMENT, GL_RENDERBUFFER, RBO);

        if (glCheckFramebufferStatus(GL_FRAMEBUFFER) != GL_FRAMEBUFFER_COMPLETE) {
            MS_ASSERT(false, "Frame Buffer failed to complete");
        }
            

        glBindFramebuffer(GL_FRAMEBUFFER, 0);
	}

    void ResizeFramebuffer(int width, int height)
    {
        if (width == 0 || height == 0) return;

        glBindTexture(GL_TEXTURE_2D, colorTexture);
        glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, width, height, 0, GL_RGB, GL_UNSIGNED_BYTE, NULL);

        glBindRenderbuffer(GL_RENDERBUFFER, RBO);
        glRenderbufferStorage(GL_RENDERBUFFER, GL_DEPTH24_STENCIL8, width, height);
    }


        

        
	

	/**
	 * @brief Called on a single thread the main/game thread before the ImGui Render Update
	 * for drawing the game scene
	 *
	 * @param deltaTime The time step from the last frame
	 *
	 */
	void Renderer3DDS::OnUpdate(float deltaTime) noexcept {
        // Scene ownership belongs to SceneManager. Fetch it for this frame only,
        // since the active scene can change or be destroyed between updates.
        Scene* scene = m_context.GetSceneManager().GetCurrentScene();
        if (viewport.x <= 0 || viewport.y <= 0) return;
        // Resize if needed
        if (viewport.x != lastViewportSize.x || viewport.y != lastViewportSize.y)
        {
            ResizeFramebuffer((int)viewport.x, (int)viewport.y);
            lastViewportSize = viewport;
        }

        // Bind framebuffer
        glBindFramebuffer(GL_FRAMEBUFFER, FBO);
        glViewport(0, 0, viewport.x, viewport.y);

        glEnable(GL_DEPTH_TEST);

        glClearColor(0.1f, 0.1f, 0.1f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        glUseProgram(shaderProgram);
        glBindVertexArray(VAO);
        if (scene) {
            // Fixed camera exposes the top, front and side of a cube at the origin.
            const glm::mat4 view = glm::lookAt(glm::vec3(6, 5, 8),
                glm::vec3(0), glm::vec3(0, 1, 0));
            const glm::mat4 projection = glm::perspective(glm::radians(45.0f),
                viewport.x / viewport.y, 0.1f, 1000.0f);
            const glm::mat4 viewProjection = projection * view;
            glUniformMatrix4fv(glGetUniformLocation(shaderProgram, "viewProjection"),
                1, GL_FALSE, glm::value_ptr(viewProjection));
            const GLint modelLocation = glGetUniformLocation(shaderProgram, "model");
            for (EntID entity : scene->GetAllEntities()) {
                const auto* transform = scene->GetComponent<Component::Transform3D>(entity);
                if (!transform) continue;
                glUniformMatrix4fv(modelLocation, 1, GL_FALSE, glm::value_ptr(transform->word_matrix));
                glDrawArrays(GL_TRIANGLES, 0, 36);
            }
        }

        // Back to default framebuffer
        glBindFramebuffer(GL_FRAMEBUFFER, 0);
	}

	
	


	/**
	 * @brief Called at the end of the application or at removing the system from the application
	 *
	 * \return
	 */
	void Renderer3DDS::OnDettach(void) noexcept {
        MS_INFO("Renderer On Detached");
        glDeleteVertexArrays(1, &VAO);
        glDeleteBuffers(1, &VBO);
        glDeleteProgram(shaderProgram);
        glDeleteFramebuffers(1, &FBO);
        glDeleteTextures(1, &colorTexture);
        glDeleteRenderbuffers(1, &RBO);
	}

}

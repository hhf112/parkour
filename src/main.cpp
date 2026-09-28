// #define DEBUG
#include "parkour/scene_manager.hpp"

#include <GLFW/glfw3.h>

#include <glad/glad.h>

#include "parkour/animator.hpp"
#include "parkour/camera.hpp"
#include "parkour/game_state.hpp"
#include "parkour/renderable.hpp"
#include "parkour/renderer.hpp"
#include "parkour/resources.hpp"
#include "parkour/util.hpp"

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

float deltaTime = 0.0f;
float lastFrame = 0.0f;

int main()
{
    GameState GameState;
    GameState.scene.mResources = &GameState.resources;
    GameState.renderer.animator = &GameState.animator;

    GLFWwindow *window = initGFLFWAndGLAD(GameState.ScreenWidth, GameState.ScreenHeight, framebuffer_size_callback,
                                          mouse_callback, scroll_callback);

    glfwSetWindowUserPointer(window, &GameState);
    glViewport(0, 0, GameState.ScreenWidth, GameState.ScreenHeight);

    GameState.resources.loadFromJSON("./resource.json");
    glCheckError();
    GameState.scene.loadEntitiesFromJSON("./entities.json");
    glCheckError();

    Renderable<SkinnedModel> freecamera;
    GameState.currentSubject = &freecamera;
    GameState.currentCamera = &freecamera.camera;
    GameState.renderer.projection = GameState.GetProjectionMatrice();
    glm::mat4 view = GameState.currentCamera->GetViewMatrix();

    for (auto &[name, shader] : GameState.resources.shaders)
    {
        shader.use();
        shader.setUniform("light.position", glm::vec3(0.0f, 100.0f, 0.0f));
        shader.setUniform("light.diffuse", glm::vec3(1.0f));
        shader.setUniform("light.ambient", glm::vec3(1.0f));
        shader.setUniform("light.specular", glm::vec3(1.0f));
        shader.setUniform("viewPos", GameState.currentCamera->pos);
        glCheckError();
    }

    GameState.animator.PlayAnimation(&GameState.resources.skinnedModels["girl"].animations["idle"]);
    while (!glfwWindowShouldClose(window))
    {
        for (auto &[name, shader] : GameState.resources.shaders)
        {
            shader.use();
            shader.setUniform("viewPos", GameState.currentCamera->pos);
            glCheckError();
        }

        float currentFrame = static_cast<float>(glfwGetTime());
        deltaTime = currentFrame - lastFrame;
        lastFrame = currentFrame;

        processInput(window, deltaTime);
        GameState.animator.UpdateAnimation(deltaTime);

        GameState.renderer.view = GameState.currentCamera->GetViewMatrix();

        glClearColor(0.05f, 0.05f, 0.05f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
        glLineWidth(10.0f);
        // glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);

        glDepthMask(GL_FALSE);
        GameState.renderer.Draw(GameState.scene.skeletalEntities["skybox"]);
        glDepthMask(GL_TRUE);

        GameState.renderer.Draw(GameState.scene.skeletalEntities["light"]);

        GameState.renderer.Draw(GameState.scene.skeletalEntities["axes"]);

        GameState.renderer.Draw(GameState.scene.skeletalEntities["quad"]);

        GameState.renderer.Draw(GameState.scene.skinnedEntities["player"]);

        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    glfwTerminate();
    return 0;
}

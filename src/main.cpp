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

    Renderable<RiggedModel> freecamera;
    GameState.currentSubject = &freecamera;
    GameState.currentCamera = &GameState.currentSubject->camera;
    GameState.renderer.projection = GameState.GetProjectionMatrice();
    glm::mat4 view = GameState.currentCamera->GetViewMatrix();

    for (auto &[name, shader] : GameState.resources.shaders)
    {
        shader.use();
        shader.setUniform("light.position", GameState.scene.skeletalEntities["light"].Position);
        shader.setUniform("light.diffuse", glm::vec3(1.0f));
        shader.setUniform("light.ambient", glm::vec3(1.0f));
        shader.setUniform("light.specular", glm::vec3(1.0f));
        shader.setUniform("viewPos", GameState.currentCamera->pos);
		shader.setUniform("light.constant",  1.0f);
		shader.setUniform("light.linear",    0.0014f);
		shader.setUniform("light.quadratic", 0.000007f);	
        glCheckError();
    }

    GameState.animator.PlayAnimation(&GameState.resources.riggedModels["girl"].animations["running"]);
	GameState.scene.riggedEntities["player"].renderOpts.showBoundaries = true;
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
        // glLineWidth(10.0f);

        glDepthMask(GL_FALSE);
        GameState.renderer.Draw(GameState.scene.skeletalEntities["skybox"]);
        glDepthMask(GL_TRUE);


        GameState.renderer.Draw(GameState.scene.riggedEntities["player"]);

        GameState.renderer.Draw(GameState.scene.skeletalEntities["light"]);

        GameState.renderer.Draw(GameState.scene.skeletalEntities["axes"]);

        GameState.renderer.Draw(GameState.scene.skeletalEntities["quad"]);


        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    glfwTerminate();
    return 0;
}

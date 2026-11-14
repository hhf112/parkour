// #define DEBUG
#include "src/actor/actor_storage.hpp"

#include <GLFW/glfw3.h>

#include <glad/glad.h>

#include "engine/animation/animator.hpp"
#include "src/game_state.hpp"
#include "src/actor/actor.hpp"
#include "engine/camera/camera.hpp"
#include "engine/renderer/renderer.hpp"
#include "engine/storage/resources.hpp"
#include "engine/util.hpp"

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>


float deltaTime = 0.0f;
float lastFrame = 0.0f;

int main()
{
    pkr::GameState game;
    game.actors.mResources = &game.resources;

    GLFWwindow *window = pkr::engineInitWithWindow(game.ScreenWidth, game.ScreenHeight);
    glfwSetWindowUserPointer(window, &game);
    glViewport(0, 0, game.ScreenWidth, game.ScreenHeight);

    game.resources.loadFromJSON("./levels/resource.json");
    glCheckError();

    pkr::PrefabJSONParser actorsj(&game.resources, &game.actors);
    actorsj.loadEntitiesFromJSON("./levels/prefab.json");
    glCheckError();

    game.currentSubject = &game.actors.riggedActors["player"];
    game.currentCamera = &game.currentSubject->camera;
    game.renderer.projection = game.GetProjectionMatrice();
    glm::mat4 view = game.currentCamera->GetViewMatrix();

    if (game.currentCamera)
    {
        for (auto &[name, shader] : game.resources.shaders)
        {
            shader.use();
            if (game.currentCamera)
                shader.setUniform("viewPos", game.currentCamera->pos);
            shader.setUniform("light.position", game.actors.staticActors["light"].pos);
            shader.setUniform("light.diffuse", glm::vec3(1.0f));
            shader.setUniform("light.ambient", glm::vec3(1.0f));
            shader.setUniform("light.specular", glm::vec3(1.0f));
            shader.setUniform("light.constant", 1.0f);
            shader.setUniform("light.linear", 0.0014f);
            shader.setUniform("light.quadratic", 0.000007f);
        }
    }

    game.actors.riggedActors["player"].ropts.showBoundaries = false;

    while (!glfwWindowShouldClose(window))
    {
        float currentFrame = static_cast<float>(glfwGetTime());
        deltaTime = currentFrame - lastFrame;
        lastFrame = currentFrame;

        // std::cerr << 1 / deltaTime << " FPS\n";

        for (auto &[name, shader] : game.resources.shaders)
        {
            shader.use();
            if (game.currentCamera)
                shader.setUniform("viewPos", game.currentCamera->pos);
            glCheckError();
        }

        pkr::processInput(window, deltaTime, game.currentSubject);
        game.currentSubject->animator->updateTime(deltaTime);

        game.renderer.view = game.currentCamera->GetViewMatrix();

        glClearColor(0.05f, 0.05f, 0.05f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
        glLineWidth(10.0f);

        glDepthMask(GL_FALSE);
        game.renderer.Draw(game.actors.staticActors["skybox"]);
        glDepthMask(GL_TRUE);

        game.renderer.Draw(game.actors.riggedActors["player"]);

        game.renderer.Draw(game.actors.staticActors["light"]);

        game.renderer.Draw(game.actors.staticActors["axes"]);

        game.renderer.Draw(game.actors.staticActors["quad"]);

        glfwSwapBuffers(window);
        game.keyboard.reset_keyboard();
        glfwPollEvents();
    }

    glfwTerminate();
    return 0;
}

#pragma once
#include "engine/basic_types.hpp"
#include "src/const.hpp"
#include "src/actor/actor.hpp"
#include "engine/3d/model.hpp"
#include "engine/shader.hpp"
#include "src/actor/actor_storage.hpp"
#include <engine/renderer/renderer.hpp>
#include <engine/storage/resources.hpp>

#include <GLFW/glfw3.h>

namespace pkr
{

struct KeyboardState
{

    enum class KeyState : uint8_t
    {
        UNPRESSED,
        PRESSED,
        RELEASED,
    };

    KeyState keys[GLFW_KEY_LAST + 1];
    GLenum pressed = 0;
    GLenum unpressed = 0;
    GLenum released = 0;

    void reset_keyboard()
    {
        GLFW_KEY_LAST;
        for (GLenum i = 32; i < (GLFW_KEY_LAST + 1); i++)
            keys[i] = KeyState::UNPRESSED;
        pressed = 0;
        unpressed = 0;
        released = 0;
    }

    KeyboardState()
    {
        reset_keyboard();
    }
};

class GameState
{
  public:
    // constructor
    GameState()
    {
        using pkr::mvmt;
        unit_dirs[FORWARD] = glm::vec3(0.f, 0.f, 1.f);
        unit_dirs[BACKWARD] = glm::vec3(0.f, 0.f, -1.f);
        unit_dirs[LEFT] = glm::vec3(-1.f, 0.f, 0.f);
        unit_dirs[RIGHT] = glm::vec3(1.f, 0.f, 0.f);
        unit_dirs[UP] = glm::vec3(0.f, 1.f, 0.f);

        mv_keybinds[FORWARD] = GLFW_KEY_W;
        mv_keybinds[LEFT] = GLFW_KEY_A;
        mv_keybinds[BACKWARD] = GLFW_KEY_S;
        mv_keybinds[RIGHT] = GLFW_KEY_D;
        mv_keybinds[UP] = GLFW_KEY_SPACE;
    }

    glm::mat4 GetProjectionMatrice()
    {
        return glm::perspective(fov, ar, near, far);
    }

    Actor<RiggedModel> *currentSubject = nullptr;
    Camera *currentCamera = nullptr;
    KeyboardState keyboard;

    Renderer renderer;
    ResourceStorage resources;
    EntityRecord actors;
	RIDManager rids;

    GLenum mv_keybinds[mvmt::COUNT];
    int32_t kpressed = 0;
    int32_t kunpressed = 0;
    int32_t kreleased = 0;

    float ScreenWidth = 1080;
    float ScreenHeight = 720;
    float fov = glm::radians(120.0f);
    float near = 0.1f;
    float far = pkr::dft_fovl;
    float ar = (float)ScreenWidth / (float)ScreenHeight;
};

GLFWwindow *engineInitWithWindow(float SCR_WIDTH, float SCR_HEIGHT);

void framebuffer_size_cb(GLFWwindow *window, int width, int height);
void mouse_cb(GLFWwindow *window, double xpos, double ypos);
void processInput(GLFWwindow *window, float deltaTime, Actor<RiggedModel> *player);
void scroll_cb(GLFWwindow *window, double xoffset, double yoffset);
void key_cb(GLFWwindow *window, int key, int scancode, int action, int mods);
} // namespace pkr

#include "src/const.hpp"
#include "engine/camera/camera.hpp"
#include "engine/3d/model.hpp"
#include <src/game_state.hpp>

namespace pkr
{
GLFWwindow *engineInitWithWindow(float SCR_WIDTH, float SCR_HEIGHT)
{

    glfwInit();
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

#ifdef __APPLE__
    glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);
#endif

    GLFWwindow *window = glfwCreateWindow(SCR_WIDTH, SCR_HEIGHT, "parkour", NULL, NULL);
    if (window == NULL)
    {
        std::cout << "Failed to create GLFW window" << std::endl;
        glfwTerminate();
        return nullptr;
    }
    glfwMakeContextCurrent(window);
    glfwSwapInterval(0);
    glfwSetFramebufferSizeCallback(window, framebuffer_size_cb);
    glfwSetCursorPosCallback(window, mouse_cb);
    glfwSetScrollCallback(window, scroll_cb);
    glfwSetKeyCallback(window, key_cb);

    glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);

    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress))
    {
        std::cout << "Failed to initialize GLAD" << std::endl;
        return nullptr;
    }

    glEnable(GL_DEPTH_TEST);

    return window;
}

void key_cb(GLFWwindow *window, int key, int scancode, int action, int mods)

{

    GameState *state = (GameState *)glfwGetWindowUserPointer(window);
    KeyboardState::KeyState *keys = state->keyboard.keys;

    using enum KeyboardState::KeyState;
    if (action == GLFW_PRESS)
    {
        keys[key] = PRESSED;
        if (keys[GLFW_KEY_ESCAPE] == PRESSED)
            glfwSetWindowShouldClose(window, true);
    }
    else if (action == GLFW_RELEASE)
    {
        keys[key] = RELEASED;
    }
}

void processInput(GLFWwindow *window, float dt, Actor<RiggedModel> *player)
{

    auto *s = static_cast<GameState *>(glfwGetWindowUserPointer(window));

    KeyboardState *keyboard = &s->keyboard;
    if (!keyboard->pressed && !keyboard->unpressed)
        return;

    GLenum *keybinds = s->mv_keybinds;

    /* movmement */
    glm::vec3 dir(0.f);

    using enum KeyboardState::KeyState;
    for (uint8_t mv_key = 0; mv_key < mvmt::COUNT; mv_key++)
    {
        switch (keyboard->keys[keybinds[mv_key]])
        {
        case PRESSED:
            dir += unit_dirs[mv_key];
            break;
        case RELEASED:
            break;
		case UNPRESSED:
            break;
        }
    }

    if (dir == glm::vec3(0.f))
        player->animator->nextNode();
    else
        player->useMvmtKey(dir, dt);
}

void framebuffer_size_cb(GLFWwindow *window, int width, int height)
{
    glViewport(0, 0, width, height);
}

void mouse_cb(GLFWwindow *window, double xposIn, double yposIn)
{
    static float lastX, lastY;
    static bool firstMouse = true;

    GameState *state = (GameState *)glfwGetWindowUserPointer(window);
    float xpos = static_cast<float>(xposIn);
    float ypos = static_cast<float>(yposIn);

    if (firstMouse)
    {
        lastX = xpos;
        lastY = ypos;
        firstMouse = false;
    }

    float xoffset = xpos - lastX;
    float yoffset = lastY - ypos;

    lastX = xpos;
    lastY = ypos;

    if (state->currentSubject != nullptr)
        state->currentSubject->useMouse(xoffset, yoffset, true);
}

void scroll_cb(GLFWwindow *window, double xoffset, double yoffset)
{
    auto *state = (GameState *)glfwGetWindowUserPointer(window);
    state->currentCamera->ProcessMouseScroll(static_cast<float>(yoffset));
}
} // namespace pkr

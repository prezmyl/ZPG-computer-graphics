//
// Created by pol0511 on 10/5/26.
//

#define GLAD_GL_IMPLEMENTATION
#include <glad/gl.h>
#undef GLAD_GL_IMPLEMENTATION

#include <GLFW/glfw3.h>

#include <cstdio>
#include <cstdlib>

#include "Application.h"

#include "CompositeTransformation.h"
#include "Model.h"
#include "Shader.h"
#include "ShaderProgram.h"
#include "Translation.h"
#include "DrawableObject.h"
#include "Rotation.h"
#include "Scale.h"
#include "Scene.h"
#include "RotationAnimation.h"
#include <glm/gtc/matrix_transform.hpp>

#include "Models/bushes.h"
#include "Models/tree.h"

#include "Models/sphere.h"

#include <random>

#include "Camera.h"
#include "LightAnimation.h"

//static - callbacks
static void error_callback(int error, const char* description)
{
    fprintf(stderr, "GLFW Error %d: %s\n", error, description);
}

static void key_callback(GLFWwindow* window, int key,
                         int scancode, int action, int mods)
{
    auto* app = static_cast<Application*>(
        glfwGetWindowUserPointer(window) //get the address of app instance, since this is static metod
    );

    //close
    if (key == GLFW_KEY_ESCAPE && action == GLFW_PRESS) {
        glfwSetWindowShouldClose(window, GLFW_TRUE);
    }
    //switch scene
    if (app && key == GLFW_KEY_1 && action == GLFW_PRESS) {
        app->setActiveScene(0);
    }

    if (app && key == GLFW_KEY_2 && action == GLFW_PRESS) {
        app->setActiveScene(1);
    }

    if (app && key == GLFW_KEY_3 && action == GLFW_PRESS) {
        app->setActiveScene(2);
    }

}

static void window_size_callback(GLFWwindow* window, int width, int height)
{
    //access to the instance of app without the need of owning it
    auto* app = static_cast<Application*>(glfwGetWindowUserPointer(window));

    if (app) {
        app->onFramebufferResize(width, height);
    }

}

//mouse movement
static void mouse_callback(GLFWwindow* window, double xpos, double ypos) {
    auto* app = static_cast<Application*>(glfwGetWindowUserPointer(window));

    if (app) {
        app->onMouseMove(xpos, ypos );
    }
}



void Application::createResources() {

    model = std::make_unique<Model>(bushes, static_cast<GLsizei>(sizeof(bushes) / (6 * sizeof(float))));
    treeModel = std::make_unique<Model>(tree, static_cast<GLsizei>(sizeof(tree) / (6 * sizeof(float))));
    sphereModel = std::make_unique<Model>(sphere, static_cast<GLsizei>(sizeof(sphere) / (6 * sizeof(float))));

    Shader vertexShader1(GL_VERTEX_SHADER,"shaders/normal.vert");
    Shader vertexShader2(GL_VERTEX_SHADER,"shaders/lambert.vert");
    Shader fragmentShader1(GL_FRAGMENT_SHADER, "shaders/normal.frag");
    Shader fragmentShader2(GL_FRAGMENT_SHADER, "shaders/lambert.frag");

    auto shaderProgram1 = std::make_unique<ShaderProgram>(vertexShader1, fragmentShader1);
    addProgram(std::move(shaderProgram1));
    auto shaderProgram2 = std::make_unique<ShaderProgram>(vertexShader2, fragmentShader2);
    addProgram(std::move(shaderProgram2));

    glm::vec3 position(5.0f, 1.0f, 12.0f);
    glm::vec3 target(0.0f, 0.0f, 0.0f);
    glm::vec3 direction = glm::normalize(target - position);
    Camera camera = Camera(position,
        direction,
        glm::vec3(0.0f, 1.0f, 0.0f),
        45.0f,
        800.0f / 600.0f,
        0.1f,
        100.0f
    );
    // ===== MATERIALS =====

    // Universal material for forest objects
    Material matForest(
        glm::vec3(0.10f, 0.12f, 0.08f),
        glm::vec3(0.35f, 0.65f, 0.25f),
        glm::vec3(0.08f, 0.08f, 0.08f),
        8.0f
    );

    // Solar system
    Material matSun(
        glm::vec3(1.0f, 0.65f, 0.10f),
        glm::vec3(1.0f, 0.65f, 0.10f),
        glm::vec3(0.0f, 0.0f, 0.0f),
        1.0f
    );

    Material matEarth(
        glm::vec3(0.04f, 0.08f, 0.18f),
        glm::vec3(0.15f, 0.40f, 0.85f),
        glm::vec3(0.35f, 0.35f, 0.40f),
        32.0f
    );

    Material matMoon(
        glm::vec3(0.10f, 0.10f, 0.10f),
        glm::vec3(0.55f, 0.55f, 0.55f),
        glm::vec3(0.10f, 0.10f, 0.10f),
        8.0f
    );

    // Four spheres - Phong/Blinn-Phong demonstration
    Material matGold(
        glm::vec3(0.24725f, 0.1995f, 0.0745f),
        glm::vec3(0.75164f, 0.60648f, 0.22648f),
        glm::vec3(0.628281f, 0.555802f, 0.366065f),
        51.2f
    );

    Material matRuby(
        glm::vec3(0.1745f, 0.01175f, 0.01175f),
        glm::vec3(0.61424f, 0.04136f, 0.04136f),
        glm::vec3(0.727811f, 0.626959f, 0.626959f),
        76.8f
    );

    Material matEmerald(
        glm::vec3(0.0215f, 0.1745f, 0.0215f),
        glm::vec3(0.07568f, 0.61424f, 0.07568f),
        glm::vec3(0.633f, 0.727811f, 0.633f),
        76.8f
    );

    Material matPearl(
        glm::vec3(0.25f, 0.20725f, 0.20725f),
        glm::vec3(1.0f, 0.829f, 0.829f),
        glm::vec3(0.296648f, 0.296648f, 0.296648f),
        11.264f
    );

    //======================== SCENE 1 WOODS  ==============================
    auto sceneForest = std::make_unique<Scene>(camera); //hodnotou do kosntruktoru
    //addScene(std::move(sceneForest)); uz bych predal vlastnictvi scenes[0] a to bych musel pouzivat dale -> tohle presunu az nokonec a tam lokalni forestScene predam az do scenes[0]
    //==== GENERETED AI =====
    // lambda func temporary for transforamtion
    auto addInstance = [&](Model* mesh, glm::vec3 position, float size, bool animate = false) {
        auto transform = std::make_unique<CompositeTransformation>();

        transform->addTransformation(
            std::make_unique<Scale>(glm::vec3(size))
        );
        if (animate) {

            auto rotation = std::make_unique<Rotation>(glm::vec3(0.0f, 1.0f, 0.0f), 0.0f);
            auto animation = std::make_unique<RotationAnimation>(rotation.get(), 2.0f); //same rotation
            sceneForest->addAnimation(std::move(animation)); //this is the use of the same rotation for animations colection, passing ownship to scene
            transform->addTransformation(std::move(rotation)); //same rotation, passing ownship of rotation to CompositeTransformation

        }

        transform->addTransformation(
            std::make_unique<Translation>(position)
        );

        sceneForest->addObject(std::make_unique<DrawableObject>(
            mesh,
            programs[0].get(),
            std::move(transform),
            matForest
        ));
    };

    std::mt19937 rng(42);  // pevný seed pro opakovatelnou scénu

    std::uniform_real_distribution<float> pos(-3.5f, 3.5f);
    std::uniform_real_distribution<float> treeSize(0.20f, 0.35f);
    std::uniform_real_distribution<float> bushSize(1.0f, 2.0f);

    // Trees
    for (int i = 0; i < 20; ++i) {
        addInstance(
            treeModel.get(),
            glm::vec3(pos(rng), 0.0f, pos(rng)),
            treeSize(rng),
            i == 0
        );
    }

    // Bushes
    for (int i = 0; i < 30; ++i) {
        addInstance(
            model.get(),
            glm::vec3(pos(rng), 0.0f, pos(rng)),
            bushSize(rng)
        );
    }

    addScene(std::move(sceneForest)); //az tady ji predam

// =================== SCENE 2 - EMPTY =====================
    auto sceneLogin = std::make_unique<Scene>(camera); // copy of camera is made
    addScene(std::move(sceneLogin));

// =================== SCENE 3 - SOLOAR SYSTEM=====================
    auto sceneSolarSystem = std::make_unique<Scene>(camera);
    Light light1 = Light(POINT,glm::vec3 (0.0 ,-10.0 ,0.0), glm::vec3 (0.0 ,1.0 ,1.0), 1.0);
    Light light2 = Light(POINT,glm::vec3 (0.0 ,+10.0 ,0.0), glm::vec3 (0.0 ,1.0 ,1.0), 1.0);
    auto animation1 = std::make_unique<LightAnimation>(sceneSolarSystem->addLight(light1), glm::vec3(0.0, 1.0, 0.0));
    auto animation2 = std::make_unique<LightAnimation>(sceneSolarSystem->addLight(light2), glm::vec3(0.0, -1.0, 0.0));
    sceneSolarSystem->addAnimation(std::move(animation1));
    sceneSolarSystem->addAnimation(std::move(animation2));
    // ===== SUN =====
    auto sunTransform = std::make_unique<CompositeTransformation>();

    sunTransform->addTransformation(
        std::make_unique<Scale>(glm::vec3(0.65f))
    );

    sceneSolarSystem->addObject(std::make_unique<DrawableObject>(
        sphereModel.get(),
        programs[0].get(),
        std::move(sunTransform),
        matSun
    ));

    // ===== EARTH =====
    auto earthTransform = std::make_unique<CompositeTransformation>();

    // 1. Size of Earth
    earthTransform->addTransformation(
        std::make_unique<Scale>(glm::vec3(0.25f))
    );

    // 2. Rotation around its own axis
    auto earthSpin = std::make_unique<Rotation>(
        glm::vec3(0.0f, 1.0f, 0.0f), 0.0f
    );

    sceneSolarSystem->addAnimation(
        std::make_unique<RotationAnimation>(earthSpin.get(), 2.0f)
    );

    earthTransform->addTransformation(std::move(earthSpin));

    // 3. Distance from Sun
    earthTransform->addTransformation(
        std::make_unique<Translation>(glm::vec3(2.5f, 0.0f, 0.0f))
    );

    // 4. Revolution around Sun
    auto earthOrbit = std::make_unique<Rotation>(
        glm::vec3(0.0f, 1.0f, 0.0f), 0.0f
    );

    sceneSolarSystem->addAnimation(
        std::make_unique<RotationAnimation>(earthOrbit.get(), 0.5f)
    );

    earthTransform->addTransformation(std::move(earthOrbit));

    // Register Earth
    sceneSolarSystem->addObject(std::make_unique<DrawableObject>(
        sphereModel.get(),
        programs[1].get(),
        std::move(earthTransform),
        matEarth
    ));


    // ===== MOON =====
    auto moonTransform = std::make_unique<CompositeTransformation>();

    // 1. Moon size
    moonTransform->addTransformation(
        std::make_unique<Scale>(glm::vec3(0.10f))
    );

    // 2. Distance from Earth
    moonTransform->addTransformation(
        std::make_unique<Translation>(
            glm::vec3(0.55f, 0.0f, 0.0f)
        )
    );

    // 3. Moon revolves around Earth
    auto moonOrbit = std::make_unique<Rotation>(
        glm::vec3(0.0f, 1.0f, 0.0f), 0.0f
    );

    sceneSolarSystem->addAnimation(
        std::make_unique<RotationAnimation>(
            moonOrbit.get(), 2.0f
        )
    );

    moonTransform->addTransformation(std::move(moonOrbit));

    // 4. Earth distance from Sun
    moonTransform->addTransformation(
        std::make_unique<Translation>(
            glm::vec3(2.5f, 0.0f, 0.0f)
        )
    );

    // 5. Moon follows Earth's orbit around Sun
    auto earthOrbitForMoon = std::make_unique<Rotation>(
        glm::vec3(0.0f, 1.0f, 0.0f), 0.0f
    );

    sceneSolarSystem->addAnimation(
        std::make_unique<RotationAnimation>(
            earthOrbitForMoon.get(), 0.5f
        )
    );

    moonTransform->addTransformation(std::move(earthOrbitForMoon));

    // Register Moon
    sceneSolarSystem->addObject(
        std::make_unique<DrawableObject>(
            sphereModel.get(),
            programs[0].get(),
            std::move(moonTransform),
            matMoon
        )
    );


    // Transfer ownership of completed scene
    addScene(std::move(sceneSolarSystem));


}

Application::Application() = default;


bool Application::initialize() {
    // GLFW error callback
    glfwSetErrorCallback(error_callback);

    // Inicialization GLFW
    if (!glfwInit())
    {
        fprintf(stderr, "GLFW initialization failed\n");
        return false;
    }


    // OpenGL 3.3 Core Profile
    glfwWindowHint(
        GLFW_CONTEXT_VERSION_MAJOR,
        3
    );

    glfwWindowHint(
        GLFW_CONTEXT_VERSION_MINOR,
        3
    );

    glfwWindowHint(
        GLFW_OPENGL_PROFILE,
        GLFW_OPENGL_CORE_PROFILE
    );

    // Window creation
    this->window = glfwCreateWindow(
        800,
        600,
        "ZPG - DU02",
        nullptr,
        nullptr
    );

    if (!window)
    {
        fprintf(stderr, "Window creattion failed\n");
        return false;
    }

    //set up user pointer for switichnig scenes (intant of application is regitred)
    glfwSetWindowUserPointer(window, this);

    // OpenGL context setup
    glfwMakeContextCurrent(window);

    // VSync
    glfwSwapInterval(1);


    // Init GLAD
    if (!gladLoadGL((GLADloadfunc) glfwGetProcAddress))
    {
        fprintf(
            stderr,
            "GLAD initialization failed\n"
        );

        return false;
    }

    glEnable(GL_DEPTH_TEST); //depth test

    // Callbacks
    glfwSetKeyCallback(
        window,
        key_callback
    );

    //working with bufferSize instead of windows
    //glfwSetWindowSizeCallback(window, window_size_callback);
    glfwSetFramebufferSizeCallback(window, window_size_callback);

    //mouse movement callback registration
    glfwSetCursorPosCallback(window, mouse_callback);
    //hiding mouse cursor and locking the cursor to the window
    glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);

    createResources();

    return true;
}

Application::~Application() {
    scenes.clear(); //clear all scenes followed by destruction of all means
    programs.clear();
    treeModel.reset();
    model.reset();
    sphereModel.reset();
    if (window != nullptr) {
        glfwDestroyWindow(window);
        window = nullptr;
    }
    glfwTerminate();
}

void Application::run() {
    // for moving camera around
    float speed = 3;
    float distance;
    double now;
    double lastTime = glfwGetTime();



    while (!glfwWindowShouldClose(window))
    {
        //deltaT
        now = glfwGetTime();
        float deltaTime = static_cast<float>(now - lastTime);
        lastTime = now;

        // background color
        glClearColor(
            0.15f,
            0.15f,
            0.15f,
            1.0f
        );


        // cleaning framebuffer
        glClear(
            GL_COLOR_BUFFER_BIT |
            GL_DEPTH_BUFFER_BIT
        );

        // == using made oop interfaces ==
        //getting current active scene
        Scene* activeScene = scenes[activeSceneIdx].get();

        // update transforamtion matrix for animation of objects
        activeScene->update(glfwGetTime()); //update transformacnich matic

        //Camera - wasd - checking every iteration for continues press of the key
        if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS) {
            distance = speed * deltaTime;
            activeScene->getCamera().moveForward(distance);
        }
        if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS) {
            distance = speed * deltaTime;
            activeScene->getCamera().moveForward(-distance);
        }
        if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS) {
            distance = speed * deltaTime;
            activeScene->getCamera().moveRight(distance);
        }
        if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS) {
            distance = speed * deltaTime;
            activeScene->getCamera().moveRight(-distance);
        }

        //Camera - mouse movement for camera -> solved by callback

        //view and projection matrix to GPU -
/*      shaderProgram->use();
        shaderProgram->setMat4("viewMatrix", activeScene->getCamera().getViewMatrix());
        shaderProgram->setMat4("projectionMatrix", activeScene->getCamera().getProjectionMatrix());
*///--> passing view a projection metrix as parameters (dependency relation) to one place where model metrix is add
        glm::mat4 projection = activeScene->getCamera().getProjectionMatrix();
        glm::mat4 view = activeScene->getCamera().getViewMatrix();
        activeScene->draw(projection, view );

        // display result
        glfwSwapBuffers(window);


        // process events
        glfwPollEvents();
    }
}

void Application::addScene(std::unique_ptr<Scene> scene) {
    scenes.push_back(std::move(scene));
}

void Application::addProgram(std::unique_ptr<ShaderProgram> program) {
    programs.push_back(std::move(program));
}

void Application::setActiveScene(std::size_t idx) {
    if (idx < scenes.size()) {
        activeSceneIdx = idx;
    }
}

Scene& Application::getActiveScene() {
    return *scenes[activeSceneIdx];
}

void Application::onFramebufferResize(int width, int height) {
    glViewport(0, 0, width, height);

    for (auto& scene : scenes) {
        scene->getCamera().resize(width, height);
    }
}

void Application::onMouseMove(double xpos, double ypos) {
    //mouse control
    double deltaX;
    double deltaY;
    double deltaYaw;
    double deltaPitch;
    float sensitivity = glm::radians(0.1f);


    if (firstMouse) {
        lastMouseX = xpos;
        lastMouseY = ypos;
        firstMouse = false;
    }
    else {
        deltaX = xpos - lastMouseX;
        deltaY = ypos - lastMouseY;
        deltaYaw = deltaX * sensitivity;
        deltaPitch = -deltaY * sensitivity;

        getActiveScene().getCamera().rotate(deltaYaw, deltaPitch);

        lastMouseX = xpos;
        lastMouseY = ypos;

    }
}


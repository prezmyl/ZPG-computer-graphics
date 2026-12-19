//
// Created by pol0511 on 10/5/26.
//

#ifndef PROJECT_APPLICATION_H
#define PROJECT_APPLICATION_H
#include <memory>
#include <vector>


#include "Transformation.h"

class Rotation;
class DrawableObject;
//forward declarations
struct GLFWwindow; // -> main includes app.h, but does not know GLFWwindow
class Model;
class ShaderProgram;
class Scene;

class Application {
private:
    GLFWwindow *window = nullptr;
    std::unique_ptr<Model> model;
    std::unique_ptr<Model> treeModel;
    std::unique_ptr<Model> sphereModel;
    std::vector<std::unique_ptr<ShaderProgram>> programs;
    std::vector<std::unique_ptr<Scene>> scenes;
    std::size_t activeSceneIdx = 0;
     // mouse movement states
    double lastMouseX;
    double lastMouseY;
    bool firstMouse = true;

    void createResources();
    Scene& getActiveScene();

public:
    Application();
    ~Application();
    bool initialize();
    void run();

    void addScene(std::unique_ptr<Scene> scene);
    void addProgram(std::unique_ptr<ShaderProgram> program);
    void setActiveScene(std::size_t idx);


    void onFramebufferResize(int width, int height);

    void onMouseMove(double xpos, double ypos) ;

};


#endif //PROJECT_APPLICATION_H

//
// Created by pol0511 on 10/15/26.
//

#ifndef PROJECT_SCENE_H
#define PROJECT_SCENE_H
#include <memory>
#include <vector>

#include "Camera.h"
#include "Light.h"


class Animation;
class DrawableObject;
//class Camera;

class Scene {
private:
    //order of destruction is reversed to order of declaration (RAII,..) objects should not be destroy till some other object are using them
    std::vector<std::unique_ptr<DrawableObject>> objects;
    std::vector<std::unique_ptr<Light>> lights;
    std::vector<std::unique_ptr<Animation>> animations;
    Camera camera;

public:
    Scene(const Camera& camera);
    ~Scene();
    void addObject(std::unique_ptr<DrawableObject> object);
    void addAnimation(std::unique_ptr<Animation> animation);

    Light *addLight(Light light);
    void draw(const glm::mat4& projection, const glm::mat4& view) const;
    void update(float time);
    Camera& getCamera();
};



#endif //PROJECT_SCENE_H

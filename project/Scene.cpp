//
// Created by xpolas on 10/15/26.
//

#include "Scene.h"

#include "DrawableObject.h"
#include <utility>

#include "Animation.h"

Scene::Scene(const Camera& camera) : camera(camera){
}

Scene::~Scene() = default;

void Scene::addObject(std::unique_ptr<DrawableObject> object) {
    objects.push_back(std::move(object));
}

void Scene::addAnimation(std::unique_ptr<Animation> animation) {
    animations.push_back(std::move(animation));
}

void Scene::addLight(Light light) {
    lights.push_back(light);
}

void Scene::draw(const glm::mat4& projection, const glm::mat4& view) const {
    for (auto& object : objects) {
        object->draw(projection, view, lights);
    }
}

void Scene::update(float time) {
    //animation: abstrakce, kt. muze drzet polymorfismus
    for (auto& animation : animations) {
        animation->update(time);
    }
    //lights primo bez abstrakce: zatim
    for (auto& light: lights) {
        light.setPosition(glm::vec3(light.getPosition().x, light.getPosition().y + 0.01, light.getPosition().z));
    }
}

Camera & Scene::getCamera() {
    return camera;
}

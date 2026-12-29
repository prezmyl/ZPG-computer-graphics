//
// Created by xpolas on 10/15/26.
//

#include "Scene.h"

#include "DrawableObject.h"
#include <utility>
#include <glm/gtc/vec1.hpp>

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

Light *Scene::addLight(Light light) {
    lights.push_back(std::make_unique<Light>(light));
    return lights.back().get(); //ted na poslednim prvku je ulozen vlastni ukazatel na Light, ->get je metoda unique ptr, ktera vrati adresu Light na kterou ukazauje vlast. ukazatel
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
  /*  for (auto& light: lights) {
    //    glm::vec1 dY(0.1 * time);
        light->setPosition(glm::vec3(light->getPosition().x, 0.1 * time , light->getPosition().z));
    }*/
}

Camera & Scene::getCamera() {
    return camera;
}

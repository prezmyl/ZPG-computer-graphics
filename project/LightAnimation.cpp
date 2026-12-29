//
// Created by pol0511 on 12/29/26.
//

#include "LightAnimation.h"

LightAnimation::LightAnimation(Light *light, glm::vec3 speed) : light(light), speed(speed){
}

void LightAnimation::update(float time) {
    light->setPosition(light->getStartPosition() + speed * time);
}

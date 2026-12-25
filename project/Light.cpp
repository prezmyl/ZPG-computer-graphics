//
// Created by pol0511 on 12/24/26.
//

#include "Light.h"

Light::Light(LightType type, glm::vec3 position, glm::vec3 color, float intensity) : type(type), position(position), color(color), intensity(intensity) {
}

LightType Light::getType() const {
    return type;
}

glm::vec3 Light::getPosition() const {
    return position;
}

glm::vec3 Light::getDirection() const {
    return direction;
}

glm::vec3 Light::getColor() const {
    return color;
}

float Light::getIntensity() const {
    return intensity;
}

float Light::getRadius() const {
    return radius;
}

glm::vec3 Light::setPosition(glm::vec3 position) {
    this->position = position;
}


//
// Created by pol0511 on 12/24/26.
//

#ifndef PROJECT_LIGHT_H
#define PROJECT_LIGHT_H
#include <glm/vec3.hpp>

enum LightType {
    DIRECTIONAL,
    POINT,
    SPOT,
    AMBIENT,
};

class Light {
private:
    LightType type;
    glm::vec3 position;
    glm::vec3 startPosition;
    glm::vec3 direction;
    glm::vec3 color;
    float intensity;
    float radius;

public:
    Light(LightType type, glm::vec3 position, glm::vec3 color, float intensity); // , Point
  //  Light(LightType type, glm::vec3 direction, glm::vec3 color, float intensity);//  Directional
    //Light(LightType type, glm::vec3 position, glm::vec3 direction, glm::vec3 color, float intensity, float radius);// Spot
    LightType getType() const;
    glm::vec3 getPosition() const;
    glm::vec3 getStartPosition() const;
    glm::vec3 getDirection() const;
    glm::vec3 getColor() const;
    float getIntensity() const;
    float getRadius() const;

    void setPosition(glm::vec3 position);


};


#endif //PROJECT_LIGHT_H

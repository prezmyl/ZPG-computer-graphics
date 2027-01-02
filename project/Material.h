//
// Created by pol0511 on 1/2/27.
//

#ifndef PROJECT_MATERIAL_H
#define PROJECT_MATERIAL_H
#include <glm/vec3.hpp>


class Material {
private:
    // vec3 represents r,g,b color -> alowing to have f.g. specular to have difrent color
    glm::vec3 ambient;
    glm::vec3 diffuse;
    glm::vec3 specular;
    float shininess;

public:
    Material(glm::vec3 ambient, glm::vec3 diffuse, glm::vec3 specular, float shininess);
    glm::vec3 getAmbient() const;
    glm::vec3 getDiffuse() const;
    glm::vec3 getSpecular() const;
    float getShininess() const;
};


#endif //PROJECT_MATERIAL_H

//
// Created by pol0511 on 1/2/27.
//

#include "Material.h"

Material::Material(glm::vec3 ambient, glm::vec3 diffuse, glm::vec3 specular, float shininess) : ambient(ambient), diffuse(diffuse), specular(specular), shininess(shininess) {

}

glm::vec3 Material::getAmbient() const {
    return ambient;
}

glm::vec3 Material::getDiffuse() const {
    return diffuse;
}

glm::vec3 Material::getSpecular() const {
    return specular;
}

float Material::getShininess() const {
    return shininess;
}

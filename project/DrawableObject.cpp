//
// Created by xpolas on 10/15/26.
//

#include "DrawableObject.h"

#include <algorithm>
#include <ranges>

DrawableObject::DrawableObject(Model *model, ShaderProgram *shaderProgram, std::unique_ptr<Transformation> transformation, Material &material) : model(model), shaderProgram(shaderProgram), transformation(std::move(transformation)), material(material) {}

void DrawableObject::draw(const glm::mat4 &projection, const glm::mat4 &view, const std::vector<std::unique_ptr<Light>>& lights) const {
    shaderProgram->use();

    // transfer matrix to GPU using uniforms
    //Translation move(glm::vec3(0.25f, 0.0f, 0.0f));
    shaderProgram->setMat4("projectionMatrix", projection);
    shaderProgram->setMat4("viewMatrix", view);
    glm::mat4 matrix = transformation->getMatrix();
    shaderProgram->setMat4("modelMatrix", matrix);
    shaderProgram->setLight(lights);

    model->draw();
}



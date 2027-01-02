//
// Created by pol0511 on 10/15/26.
//

#ifndef PROJECT_DRAWABLEOBJECT_H
#define PROJECT_DRAWABLEOBJECT_H
#include <memory>
#include <vector>

#include "Material.h"
#include "Model.h"
#include "ShaderProgram.h"
#include "Transformation.h"


class DrawableObject {
private:
    Model* model;
    ShaderProgram* shaderProgram;
    std::unique_ptr<Transformation> transformation;
    Material material;

public:
    DrawableObject(Model* model, ShaderProgram* shaderProgram, std::unique_ptr<Transformation> transformation, Material &material);
    void draw(const glm::mat4 &projection, const glm::mat4 &view, const std::vector<std::unique_ptr<Light>> &lights) const;

};


#endif //PROJECT_DRAWABLEOBJECT_H

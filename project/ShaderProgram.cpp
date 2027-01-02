//
// Created by pol0511 on 10/5/26.
//

#include "ShaderProgram.h"

#include <iostream>
#include <cstdlib>
#include <glm/gtc/type_ptr.hpp>

ShaderProgram::ShaderProgram(const Shader &vertexShader, const Shader &fragmentShader) {
    id = glCreateProgram();
    if (id == 0) {
        std::cout << "Shader program creation failed" << std::endl;
        exit(EXIT_FAILURE);
    }

    //attach shaders to Program
    glAttachShader(id, vertexShader.get_id());
    glAttachShader(id, fragmentShader.get_id());

    //link Program
    glLinkProgram(id);


    //link check
    GLint linkSuccess;
    glGetProgramiv(id, GL_LINK_STATUS,&linkSuccess);

    if (linkSuccess == GL_FALSE) {
        char infoLog[1024];

        glGetProgramInfoLog(id, sizeof(infoLog), nullptr, infoLog);

        std::cout
            << "Shader program linking failed:\n"
            << infoLog
            << std::endl;
        glDeleteProgram(id);
        exit(EXIT_FAILURE);
    }

}

ShaderProgram::~ShaderProgram() {
    glDeleteProgram(id);
}

void ShaderProgram::use() const{
    glUseProgram(id);
}

void ShaderProgram::setMat4(const char *name, const glm::mat4 &matrix) const {
    GLint location = glGetUniformLocation(id, name);
    if (location == -1) {
        std::cerr << "Uniform not found: " << name << '\n';
        return;
    }
    const float* ptr = glm::value_ptr(matrix);
    glUniformMatrix4fv(location, 1, GL_FALSE, ptr);

}

void ShaderProgram::setVec3(const char *name, const glm::vec3 &vector) const {
    GLint location = glGetUniformLocation(id, name);
    if (location == -1) {
        std::cerr << "Uniform not found: " << name << '\n';
        return;
    }
    const float* ptr = glm::value_ptr(vector);
    glUniform3fv(location, 1, ptr);
}

void ShaderProgram::setInt(const char *name, int value) const {
    GLint location = glGetUniformLocation(id, name);
    if (location == -1) {
        std::cerr << "Uniform not found: " << name << '\n';
        return;
    }
    glUniform1i(location, value);
}

void ShaderProgram::setFloat(const char *name, float value) const {
    GLint location = glGetUniformLocation(id, name);
    if (location == -1) {
        std::cerr << "Uniform not found: " << name << '\n';
        return;
    }
    glUniform1f(location, value);
}

void ShaderProgram::setLight(const std::vector<std::unique_ptr<Light>> &lights) const {

    std::string name = "lightCount";
    int lightCount = static_cast<int>(lights.size());
    setInt(name.c_str(), lightCount);

    //for all lights in collection
    for (int i = 0; i < lights.size(); i++) {
        name = "lights[" + std::to_string(i) + "].type";
        int type = lights[i]->getType();
        setInt(name.c_str(), type);

        name = "lights[" + std::to_string(i) + "].position"; //find out uniform location by name,(string name offset representation) not by classic offset
        glm::vec3 position = lights[i]->getPosition();
        setVec3(name.c_str(), position);

        name = "lights[" + std::to_string(i) + "].direction"; //find out uniform location by name,(string name offset representation) not by classic offset
        glm::vec3 direction = lights[i]->getDirection();
        setVec3(name.c_str(), direction);

        name = "lights[" + std::to_string(i) + "].color"; //find out uniform location by name,(string name offset representation) not by classic offset
        glm::vec3 color = lights[i]->getColor();
        setVec3(name.c_str(), color);

        name = "lights[" + std::to_string(i) + "].intensity";
        float intensity = lights[i]->getIntensity();
        setFloat(name.c_str(), intensity);

        name = "lights[" + std::to_string(i) + "].intensity";
        float radius = lights[i]->getIntensity();
        setFloat(name.c_str(), radius);


    }

}

void ShaderProgram::setMaterial(const Material &material) const {

    std::vector<std::string> names = {"Material.ambient","Material.diffuse","Material.specular", "Material.shininess"};

    glm::vec3 ambient = material.getAmbient();
    setVec3(names[0].c_str(), ambient);

    glm::vec3 diffuse = material.getDiffuse();
    setVec3(names[1].c_str(), diffuse);

    glm::vec3 specular = material.getSpecular();
    setVec3(names[2].c_str(), specular);

    float shininess = material.getShininess();
    setFloat(names[3].c_str(), shininess);
    
}



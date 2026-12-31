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

void ShaderProgram::setLight(const std::vector<std::unique_ptr<Light>> &lights) const {

    std::string name = "lightCount";
    GLint location = glGetUniformLocation(id, name.c_str());
    if (location == -1) {
        std::cerr << "Uniform not found: " << name << '\n';
        return;
    }
    int lightCount = static_cast<int>(lights.size());
    glUniform1i(location, lightCount);

    // const float* ptr = glm::value_ptr(lights[0].getPosition());
    //glUniform3fv(location, 1, ptr);
    for (int i = 0; i < lights.size(); i++) {
        std::string name = "lights["+ std::to_string(i) +"].position"; //find out uniform location by name,(string name offset representation) not by classic offset
        GLint location = glGetUniformLocation(id, name.c_str());
        if (location == -1) {
            std::cerr << "Uniform not found: " << name << '\n';
            return;
        }
        glm::vec3 position = lights[i]->getPosition();
        const float* ptr = glm::value_ptr(position); //ne const float* ptr = glm::value_ptr(lights[i].getPosition()); takhle ta zkopirovana hodnota hnde zanikne ukazatel na ni bude nplatny
        glUniform3fv(location, 1, ptr);

    }


}



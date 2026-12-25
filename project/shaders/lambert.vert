#version 330 core
//from model - VAO/VBO structuralization
layout (location = 0) in vec3 position;
layout (location = 1) in vec3 normal;
//output from vertex shader serves as input to fragment shader
//out vec3 vertexColor;
out vec3 worldSurfaceNormal;
out vec3 worldPosition;
//out vec4 worldLightPosition;

//from ShaderProgram(setMat4) - uniform transformation matrices
uniform mat4 modelMatrix;
uniform mat4 viewMatrix;
uniform mat4 projectionMatrix;

//from ShaderProgram
struct Light {
    int type;
    vec3 position;
    vec3 direction;
    vec3 color;
    float intensity;
    float radius;
};

uniform Light lights[10];
uniform int lightCount;

void main()
{
    // vec3 world_ = vec3(vezme prvni 3 z (mat4 * vec4(vec3, w)))
    worldPosition =vec3( modelMatrix * vec4(position, 1.0)); //modelMatrix * local position = postion in world space for difuse part of Lambert
    // normal transformation must take uniform transformation(unrate scaling) into account -> using normal matrix for transformation
    mat3 normalMetrix = transpose(inverse(mat3(modelMatrix)));
    worldSurfaceNormal = normalMetrix * normal;
    // Convert normal components from [-1, 1] to [0, 1]
    //vertexColor = normal * 0.5 + 0.5;

   /* if (gl_VertexID > 36443) {
        vertexColor = vec3(0.0, 1.0, 1.0); //  leaves
    } else {
        vertexColor = vec3(1.0, 0.0, 1.0); //  trunk
    }*/

    // Transform vertex into clip space
    gl_Position = projectionMatrix * viewMatrix * modelMatrix * vec4(position, 1.0);
}
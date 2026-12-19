#version 330 core

// inputs to this frag (are outputs from vertex shader)
in vec3 vertexColor; //tuhle uz nebudem potrebovat az budem barvu pocitat ve frag
in vec3 surfaceNormal;
in vec4 worldPosition;
//in vec4 worldLightPosition;

//output from this frag
out vec4 FragColor;

void main()
{
    float shade = 0.3 + 0.7 * abs(normalize(surfaceNormal).y);

//====== Id - difuse part of Lambert Light model ======
    // L^ normalizovany(jednotkovy) vektor od fragmentu ke zdroji


    FragColor = vec4(shade * vertexColor, 1.0);
}
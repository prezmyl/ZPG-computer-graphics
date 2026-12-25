#version 330 core

// inputs to this frag (are outputs from vertex shader)
//in vec3 vertexColor; //tuhle uz nebudem potrebovat az budem barvu pocitat ve frag
in vec3 worldSurfaceNormal; //N^
in vec3 worldPosition;
in vec3 worldLightPosition;


//output from this frag
out vec4 FragColor;

void main()
{

    //vec3 worldLightPosition = vec3 (0.0 ,-10.0 ,0.0);

//====== Lambert Light model ======
    //====== Ia - ambient part of
    vec3 ambient = vec3(0.1, 0.1, 0.1);

    //====== Id - difuse part of
    // L^ normalizovany(jednotkovy) vektor od fragmentu ke zdroji
    vec3 directionToLight = worldLightPosition - worldPosition;
    // n.t = |n||t| cos(a) -> if normalize |n|=1,|t|= 1
    // n.t = cos(a)
    // dot product on normalize vecs (worldNormal went through interpolation during rasterization, do normalization again in this fragment shader)
    float diff = max(0, dot(normalize(directionToLight), normalize(worldSurfaceNormal)));
    vec3 objectColor = vec3 (0.385 , 0.647 , 0.812);
    vec3 diffuse = diff * objectColor;
    //==== I = ambient + Id and alphaCanal = 1.0 -> nepruhledny
    FragColor = vec4(ambient + diffuse, 1.0);
}
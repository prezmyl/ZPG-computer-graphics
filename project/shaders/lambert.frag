#version 330 core

// inputs to this frag (are outputs from vertex shader)
//in vec3 vertexColor; //tuhle uz nebudem potrebovat az budem barvu pocitat ve frag
in vec4 worldSurfaceNormal; //N^
in vec4 worldPosition;


//output from this frag
out vec4 FragColor;

void main()
{

    vec4 lightPosition = vec4 (0.0 ,10.0 ,0.0, 1.0);

//====== Lambert Light model ======
    //====== Ia - ambient part of
    vec4 Ia = vec4(0.1, 0.1, 0.1, 1.0);

    //====== Id - difuse part of
    // L^ normalizovany(jednotkovy) vektor od fragmentu ke zdroji
    vec4 L = normalize(worldLightPostion - worldPosition);
    vec4 Id = max(0, dot(L, worldSurfaceNormal));

    //==== I = Ia + Id
    FragColor = Ia + Id;
}
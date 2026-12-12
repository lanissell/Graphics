#version 330 core

layout (location = 0) in vec3 position;

layout (std140) uniform Frame
{
    mat4 viewProjection;
    mat4 lightSpace;
    vec4 cameraPosition;
    vec4 lightDirection;
    vec4 lightColor;
    vec4 shadowSettings;
};

layout (std140) uniform Object
{
    mat4 model;
    mat4 normalMatrix;
    vec4 material;
};

void main()
{
    gl_Position = lightSpace * model * vec4(position, 1.0);
}

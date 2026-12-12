#version 330 core

layout (location = 0) in vec3 position;
layout (location = 1) in vec3 normal;
layout (location = 2) in vec2 uv;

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

out vec3 worldPosition;
out vec3 worldNormal;
out vec2 texCoord;
out vec4 lightSpacePosition;

void main()
{
    vec4 world = model * vec4(position, 1.0);
    gl_Position = viewProjection * world;
    worldPosition = world.xyz;
    worldNormal = mat3(normalMatrix) * normal;
    texCoord = uv;
    lightSpacePosition = lightSpace * world;
}

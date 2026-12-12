#version 330 core

in vec3 worldPosition;
in vec3 worldNormal;
in vec2 texCoord;

layout (std140) uniform Frame
{
    mat4 viewProjection;
    vec4 cameraPosition;
    vec4 lightDirection; // direction of the sun rays
    vec4 lightColor;     // rgb - color, w - ambient strength
};

layout (std140) uniform Object
{
    mat4 model;
    mat4 normalMatrix;
    vec4 material;       // x - specular strength, y - shininess
};

out vec4 color;

uniform sampler2D ourTexture;

void main()
{
    vec3 albedo = texture(ourTexture, texCoord).rgb;
    vec3 normal = normalize(worldNormal);
    vec3 toLight = -normalize(lightDirection.xyz);
    vec3 toCamera = normalize(cameraPosition.xyz - worldPosition);

    float lambert = max(dot(normal, toLight), 0.0);
    vec3 reflected = reflect(-toLight, normal);
    float highlight = lambert > 0.0 ? pow(max(dot(toCamera, reflected), 0.0), material.y) : 0.0;

    vec3 ambient = lightColor.w * albedo;
    vec3 diffuse = lambert * albedo;
    vec3 specular = vec3(material.x * highlight);

    color = vec4((ambient + diffuse + specular) * lightColor.rgb, 1.0);
}

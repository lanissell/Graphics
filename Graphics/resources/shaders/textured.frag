#version 330 core

in vec3 worldPosition;
in vec3 worldNormal;
in vec2 texCoord;
in vec4 lightSpacePosition;

layout (std140) uniform Frame
{
    mat4 viewProjection;
    mat4 lightSpace;
    vec4 cameraPosition;
    vec4 lightDirection; // direction of the sun rays
    vec4 lightColor;     // rgb - color, w - ambient strength
    vec4 shadowSettings; // x - PCF enabled
};

layout (std140) uniform Object
{
    mat4 model;
    mat4 normalMatrix;
    vec4 material;       // x - specular strength, y - shininess
};

out vec4 color;

uniform sampler2D ourTexture;
uniform sampler2D shadowMap;

// Returns 0 when the fragment is lit and 1 when it is fully in shadow.
float compute_shadow()
{
    // Light clip space -> NDC [-1, 1] -> shadow map texture coordinates and depth [0, 1].
    vec3 coords = lightSpacePosition.xyz / lightSpacePosition.w * 0.5 + 0.5;
    if (coords.z > 1.0)
    {
        return 0.0;
    }

    if (shadowSettings.x < 0.5)
    {
        return coords.z > texture(shadowMap, coords.xy).r ? 1.0 : 0.0;
    }

    // PCF: average the depth test over a 3 x 3 block of neighbouring texels.
    vec2 texelSize = 1.0 / vec2(textureSize(shadowMap, 0));
    float shadow = 0.0;
    for (int x = -1; x <= 1; ++x)
    {
        for (int y = -1; y <= 1; ++y)
        {
            float closestDepth = texture(shadowMap, coords.xy + vec2(x, y) * texelSize).r;
            shadow += coords.z > closestDepth ? 1.0 : 0.0;
        }
    }
    return shadow / 9.0;
}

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
    float shadow = compute_shadow();

    color = vec4((ambient + (1.0 - shadow) * (diffuse + specular)) * lightColor.rgb, 1.0);
}

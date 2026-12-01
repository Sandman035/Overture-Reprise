#version 430 core

#extension GL_ARB_bindless_texture : require

#define PI 3.1415926535897932384626433832795

out vec4 FragColor;

in vec3 FragPos;
in vec3 Normal;
in vec2 UV;

uniform vec3 viewPos;

layout(bindless_sampler) uniform sampler2D diffuse;
layout(bindless_sampler) uniform sampler2D ao;
layout(bindless_sampler) uniform sampler2D specular;

struct PointLight {
    vec3 pos;
    vec3 colour;
    float intensity;
};

struct DirectionalLight {
    vec3 direction;
    vec3 colour;
    float intensity;
};

layout(std430, binding = 0) buffer PointLightBuffer {
    PointLight point_lights[];
};

layout(std430, binding = 1) buffer DirectionalLightBuffer {
    DirectionalLight directional_lights[];
};

void main()
{
    vec3 objectColor = texture(diffuse, UV).xyz * texture(ao, UV).x;
    float specular_intensity = texture(specular, UV).x;

    vec3 norm = normalize(Normal);
    vec3 viewDir = normalize(viewPos - FragPos);

    vec3 diffuse_colour = vec3(0.0);
    vec3 specular_colour = vec3(0.0);

    for (int i = 0; i < directional_lights.length(); i++)
    {
        DirectionalLight light = directional_lights[i];

        vec3 lightDir = -normalize(light.direction); // no idea if the - is required

        vec3 light_colour = light.colour * light.intensity;

        // Diffuse

        float diff = max(dot(norm, lightDir), 0.0);
        diffuse_colour += diff * light_colour * objectColor / PI;

        // Specular

        vec3 halfwayDir = normalize(lightDir + viewDir);

        float spec = pow(max(dot(norm, halfwayDir), 0.0), 64);
        specular_colour += spec * specular_intensity * light_colour;
    }

    for (int i = 0; i < point_lights.length(); i++)
    {
        PointLight light = point_lights[i];

        vec3 lightDir = normalize(light.pos - FragPos);

        float distance = length(light.pos - FragPos);
        float attenuation = 1.0 / max(distance * distance, 0.0001);
        vec3 light_colour = light.colour * light.intensity * attenuation;

        // Diffuse

        float diff = max(dot(norm, lightDir), 0.0);
        diffuse_colour += diff * light_colour * objectColor / PI;

        // Specular

        vec3 halfwayDir = normalize(lightDir + viewDir);

        float spec = pow(max(dot(norm, halfwayDir), 0.0), 64);
        specular_colour += spec * specular_intensity * light_colour;
    }

    vec3 ambient_colour = vec3(0.1, 0.1, 0.1) * objectColor;

    vec3 result = ambient_colour + diffuse_colour + specular_colour;
    FragColor = vec4(result, 1.0);
}

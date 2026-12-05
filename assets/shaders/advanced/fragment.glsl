#version 460 core

in vec3 vPosition;
in vec2 vUV;
in vec3 vNormal;

uniform vec4 uDiffuseColor;
uniform sampler2D uDiffuseTexture;

uniform vec4 uAmbientColor;
uniform float uAmbientStrength;

uniform vec3 uLightPosition;
uniform vec4 uLightColor;
uniform float uSpecularStrength;
uniform float uShininess;

uniform vec3 uCameraPosition;

out vec4 fColor;

void main()
{
    vec3 normal = normalize(vNormal);
    vec3 lightDirection = normalize(uLightPosition - vPosition);
    vec3 cameraDirection = normalize(uCameraPosition - vPosition);

    vec4 ambientLight = uAmbientColor * uAmbientStrength;

    float diffuseStrength = max(dot(vNormal, lightDirection), 0.0);
    vec4 diffuseLight = uLightColor * diffuseStrength;

    vec3 reflectionDirection = reflect(-lightDirection, normal);
    float specularStrength = pow(max(dot(cameraDirection, reflectionDirection), 0.0), uShininess) * uSpecularStrength;
    vec4 specularLighting = uLightColor * specularStrength;

    vec4 light = ambientLight + diffuseLight + specularLighting;

    fColor = texture(uDiffuseTexture, vUV) * uDiffuseColor * light;
} 
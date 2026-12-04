#version 460 core

in vec2 vUV;

uniform vec4 uDiffuseColor;
uniform sampler2D uDiffuseTexture;

out vec4 fColor;

void main()
{
    fColor = texture(uDiffuseTexture, vUV) * vec4(uDiffuseColor.x, uDiffuseColor.y, uDiffuseColor.z, uDiffuseColor.w);
} 
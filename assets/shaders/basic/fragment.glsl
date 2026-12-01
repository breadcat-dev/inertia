#version 460 core

uniform vec4 uBaseColor;

out vec4 oColor;

void main()
{
    oColor = vec4(uBaseColor.x, uBaseColor.y, uBaseColor.z, uBaseColor.w);
} 
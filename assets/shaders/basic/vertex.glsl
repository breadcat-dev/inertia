#version 460 core

layout (location = 0) in vec3 aPosition;

void main()
{
    gl_Position = vec4(aPosition.z, aPosition.y, -aPosition.x, 1.0);
}
#version 460 core

layout (location = 0) in vec3 aPosition;
layout (location = 1) in vec2 aUV;

uniform mat4 uModelMatrix;
uniform mat4 uViewMatrix;
uniform mat4 uPerspectiveMatrix;

out vec2 vUV;

void main()
{
    gl_Position = uPerspectiveMatrix * uViewMatrix * uModelMatrix * vec4(aPosition, 1.0);
    
    vUV = aUV;
}
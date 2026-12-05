#version 460 core

layout(location = 0) in vec3 aPosition;
layout(location = 1) in vec2 aUV;
layout(location = 2) in vec3 aNormal;

uniform mat4 uModelMatrix;
uniform mat4 uViewMatrix;
uniform mat4 uPerspectiveMatrix;

out vec3 vPosition;
out vec2 vUV;
out vec3 vNormal;

void main()
{
    vec4 position = uModelMatrix * vec4(aPosition, 1.0);
    gl_Position = uPerspectiveMatrix * uViewMatrix * position;
    
    vPosition = vec3(position);
    vUV = aUV;
    vNormal = mat3(transpose(inverse(uModelMatrix))) * aNormal;
}
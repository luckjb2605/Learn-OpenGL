#version 330 core
layout(location = 0) in vec3 aPos;
uniform float offSet;
out vec4 vecPos;

void main() {
  gl_Position = vec4(aPos.x + offSet, -aPos.y, aPos.z, 1.0f);
  vecPos = gl_Position;
}
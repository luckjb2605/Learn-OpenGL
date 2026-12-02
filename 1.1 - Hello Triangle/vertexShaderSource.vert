// OpenGL 3.3, core profile
#version 330 core

// Assign index to input variable aPos.
layout(location = 0) in vec3 aPos;

void main() {
  // gl_Position is the output of the vertex shader.
  gl_Position = vec4(aPos.x, aPos.y, aPos.z, 1.0);
}
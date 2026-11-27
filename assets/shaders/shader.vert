#version 430 core

// Inputs
layout (location = 0) in vec3 in_pos;

// Outputs
layout (location = 0) out vec3 out_color;

// Uniforms

void main()
{
  gl_Position = vec4(in_pos, 1.0);
}

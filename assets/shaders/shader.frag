#version 430 core

// Inputs
layout (location = 0) in vec3 in_color;

// Outputs
layout (location = 0) out vec4 out_color;

// Uniforms

void main()
{
  out_color = vec4(in_color, 1.0);
}

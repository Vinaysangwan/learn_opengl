#version 430 core

// Inputs

// Outputs
layout (location = 0) out vec4 out_color;

// Uniforms
uniform vec4 u_color;

void main()
{
  out_color = u_color;
}

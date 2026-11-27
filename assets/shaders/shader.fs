#version 430 core

// Inputs
layout (location = 0) in vec3 in_color;
layout (location = 1) in vec2 in_uv;

// Outputs
layout (location = 0) out vec4 out_color;

// Uniforms
uniform sampler2D u_tex_sampler;

void main()
{
  out_color = texture(u_tex_sampler, in_uv) * vec4(in_color, 1.0);
}

#version 430 core

// Inputs
layout (location = 0) in vec3 in_pos;
layout (location = 1) in vec3 in_color;
layout (location = 2) in vec2 in_uv;

// Outputs
layout (location = 0) out vec3 out_color;
layout (location = 1) out vec2 out_uv;

// Uniforms
uniform float u_offset_x;
uniform float u_offset_y;

void main()
{
  vec3 pos = in_pos + vec3(u_offset_x, u_offset_y, 0.0);
  gl_Position = vec4(pos, 1.0);

  out_color = in_color;
  out_uv = in_uv;
}

#include "shader.h"
#include "utils.h"

#include <stdio.h>
#include <stdlib.h>

#include <glad/gl.h>

GLuint shader_create_id(const char* file_path, GLenum shader_type)
{
  const char* source_code = read_file(file_path);
  if (!source_code)
  {
    return 0;
  }

  GLuint shader_id = glCreateShader(shader_type);
  glShaderSource(shader_id, 1, &source_code, NULL);
  free((void*)source_code);

  glCompileShader(shader_id);

  int success = 0;
  glGetShaderiv(shader_id, GL_COMPILE_STATUS, &success);
  if (!success)
  {
    char info_log[1024] = {0};
    glGetShaderInfoLog(shader_id, 1024, NULL, info_log);

    char *shader_name = shader_type == GL_VERTEX_SHADER ? "Vertex" : "Fragment";
    printf("Failed to Compile %s Shader: %s\n", shader_name, info_log);
    return 0;
  }

  return shader_id;
}

Shader shader_create(const char *vert_file_path, const char *frag_file_path)
{
  GLuint vert_id = shader_create_id(vert_file_path, GL_VERTEX_SHADER);
  GLuint frag_id = shader_create_id(frag_file_path, GL_FRAGMENT_SHADER);

  GLuint program_id = glCreateProgram();
  glAttachShader(program_id, vert_id);
  glAttachShader(program_id, frag_id);

  glLinkProgram(program_id);

  int success = 0;
  glGetProgramiv(program_id, GL_LINK_STATUS, &success);
  if (!success)
  {
    char info_log[1024] = {0};
    glGetProgramInfoLog(program_id, 1024, NULL, info_log);

    printf("Failed to Link Shader Program: %s\n", info_log);
  }

  glDetachShader(program_id, vert_id);
  glDetachShader(program_id, frag_id);

  glDeleteShader(vert_id);
  glDeleteShader(frag_id);

  return (Shader){
    .id = program_id
  };
}

void shader_cleanup(Shader *self)
{
  shader_stop();
  glDeleteProgram(self->id);
}

void shader_use(Shader* self)
{
  glUseProgram(self->id);
}

void shader_stop()
{
  glUseProgram(0);
}

GLint shader_get_location(Shader *self, const char *name)
{
  GLint location = glGetUniformLocation(self->id, name);
  if (location < 0)
  {
    printf("Failed to get Uniform Location: %s\n", name);
  }

  return location;
}

void shader_set_bool(Shader* self, const char* name, bool value)
{
  GLint location = shader_get_location(self, name);
  glUniform1i(location, value);
}

void shader_set_int(Shader* self, const char* name, int value)
{
  GLint location = shader_get_location(self, name);
  glUniform1i(location, value);
}

void shader_set_float(Shader* self, const char* name, float value)
{
  GLint location = shader_get_location(self, name);
  glUniform1f(location, value);
}

void shader_set_double(Shader* self, const char* name, double value)
{
  GLint location = shader_get_location(self, name);
  glUniform1d(location, value);
}

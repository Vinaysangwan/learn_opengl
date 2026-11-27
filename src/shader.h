#pragma once

typedef struct
{
  unsigned int id;
} Shader;

Shader shader_create(const char* vert_file_path, const char* frag_file_path);
void shader_cleanup(Shader *self);

void shader_use(Shader* self);
void shader_stop();

int shader_get_location(Shader* self, const char* name);

void shader_set_bool(Shader* self, const char* name, bool value);
void shader_set_int(Shader* self, const char* name, int value);
void shader_set_float(Shader* self, const char* name, float value);
void shader_set_double(Shader* self, const char* name, double value);

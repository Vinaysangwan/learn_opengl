#include "utils.h"

#include <stdio.h>
#include <stdlib.h>

char *read_file(const char *file_name)
{
  FILE *file;
  errno_t err = fopen_s(&file, file_name, "rb");
  if (err != 0)
  {
    printf("Failed to open file: %s\n", file_name);
    return NULL;
  }

  fseek(file, 0, SEEK_END);
  size_t size = ftell(file);
  fseek(file, 0, SEEK_SET);

  char* buffer = malloc(size + 1);
  fread(buffer, sizeof(char), size, file);
  buffer[size] = 0;

  fclose(file);
  return buffer;
}
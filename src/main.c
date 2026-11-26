#include <stdio.h>
#include <stdlib.h>
#include <SDL3/SDL.h>
#include <glad/gl.h>

#include "utils.h"

#define WINDOW_WIDTH 1200
#define WINDOW_HEIGHT 720

void GLAD_API_PTR gl_debug_callback(GLenum source, GLenum type, GLuint id, GLenum severity,
                                         GLsizei length, const GLchar* message, const void* user)
{
  if(severity == GL_DEBUG_SEVERITY_LOW || 
     severity == GL_DEBUG_SEVERITY_MEDIUM ||
     severity == GL_DEBUG_SEVERITY_HIGH)
  {
    printf("OpenGL Error: %s\n", message);
  }
  else
  {
    printf("%s\n", (char*)message);
  }
}

int main()
{
  if (!SDL_Init(SDL_INIT_VIDEO))
  {
    printf("Failed to Init SDL: %s\n", SDL_GetError());
    return -1;
  }

  SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 4);
  SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 3);
  SDL_GL_SetAttribute(SDL_GL_CONTEXT_PROFILE_MASK, SDL_GL_CONTEXT_PROFILE_CORE);
  SDL_GL_SetAttribute(SDL_GL_CONTEXT_FLAGS, SDL_GL_CONTEXT_DEBUG_FLAG);

  SDL_Window* window = SDL_CreateWindow(
    "Learn OpenGL", 
    WINDOW_WIDTH, 
    WINDOW_HEIGHT, 
    SDL_WINDOW_OPENGL | SDL_WINDOW_HIDDEN | SDL_WINDOW_RESIZABLE
  );
  if (!window)
  {
    printf("Failed to Create Window: %s\n", SDL_GetError());
    SDL_Quit();
    return -1;
  }

  SDL_GLContext gl_context = SDL_GL_CreateContext(window);
  if (!gl_context)
  {
    printf("Failed to Create glContext: %s\n", SDL_GetError());
    SDL_DestroyWindow(window);
    SDL_Quit();
    return -1;
  }
  // SDL_GL_SetSwapInterval(1);

  if (!gladLoadGL((GLADloadfunc)SDL_GL_GetProcAddress))
  {
    printf("Failed to Load OpenGL\n");
    SDL_GL_DestroyContext(gl_context);
    SDL_DestroyWindow(window);
    SDL_Quit();
    return -1;
  }
  glViewport(0, 0, WINDOW_WIDTH, WINDOW_HEIGHT);

  // enable opengl debug flag
  {
    GLint context_flags = 0;
    glGetIntegerv(GL_CONTEXT_FLAGS, &context_flags);

    if (context_flags & GL_CONTEXT_FLAG_DEBUG_BIT)
    {
      glDebugMessageCallback(gl_debug_callback, NULL);
    }
  }

  SDL_ShowWindow(window);

  // create vertex and fragment shader
  const char* vert_source_code = read_file("assets/shaders/shader.vert");
  const char* frag_source_code = read_file("assets/shaders/shader.frag");
  if (!vert_source_code || !frag_source_code)
  {
    return -1;
  }

  // printf("Vertex Code: %s\n", vert_source_code);
  // printf("Fragment Code: %s\n", frag_source_code);

  GLuint vert_id = glCreateShader(GL_VERTEX_SHADER);
  glShaderSource(vert_id, 1, &vert_source_code, NULL);
  free((void *)vert_source_code);

  glCompileShader(vert_id);
  {
    int success = 0;
    glGetShaderiv(vert_id, GL_COMPILE_STATUS, &success);
    if (!success)
    {
      char info_log[1024] = {0};
      glGetShaderInfoLog(vert_id, 1024, NULL, info_log);
      printf("Failed to Compile Vertex Shader: %s\n", info_log);
      return -1;
    }
  }

  GLuint frag_id = glCreateShader(GL_FRAGMENT_SHADER);
  glShaderSource(frag_id, 1, &frag_source_code, NULL);
  free((void *)frag_source_code);

  glCompileShader(frag_id);
  {
    int success = 0;
    glGetShaderiv(frag_id, GL_COMPILE_STATUS, &success);
    if (!success)
    {
      char info_log[1024] = {0};
      glGetShaderInfoLog(frag_id, 1024, NULL, info_log);
      printf("Failed to Compile fragment Shader: %s\n", info_log);
      return -1;
    }
  }

  GLuint program_id = glCreateProgram();
  glAttachShader(program_id, vert_id);
  glAttachShader(program_id, frag_id);
  glLinkProgram(program_id);
  {
    int success = 0;
    
    glGetProgramiv(program_id, GL_LINK_STATUS, &success);
    if (!success)
    {
      char info_log[1024] = {0};
      glGetProgramInfoLog(frag_id, 1024, NULL, info_log);
      printf("Failed to Link Program: %s\n", info_log);
      return -1;
    }
  }

  glDetachShader(program_id, vert_id);
  glDetachShader(program_id, frag_id);
  glDeleteShader(vert_id);
  glDeleteShader(frag_id);

  float vertices[] = {
        // Pos                  // Color
    -0.5f , 0.5f , 0.0f,      1.0f, 0.0f, 0.0f,
    -0.5f , -0.5f, 0.0f,      1.0f, 1.0f, 0.0f,
     0.5f , 0.5f , 0.0f,      0.0f, 1.0f, 0.0f,

     0.5f , 0.5f , 0.0f,      0.0f, 1.0f, 0.0f,
    -0.5f , -0.5f, 0.0f,      1.0f, 1.0f, 0.0f,
     0.5f , -0.5f, 0.0f,      0.0f, 0.0f, 1.0f,
  };

  GLuint vao;
  glGenVertexArrays(1, &vao);
  glBindVertexArray(vao);

  GLuint vbo;
  glGenBuffers(1, &vbo);
  glBindBuffer(GL_ARRAY_BUFFER, vbo);
  glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);

  // glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)0);
  glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)0);
  glEnableVertexAttribArray(0);

  // glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)(3 * sizeof(float)));
  glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)(3 * sizeof(float)));
  glEnableVertexAttribArray(1);

  glBindVertexArray(0);
  glBindBuffer(GL_ARRAY_BUFFER, 0);
  glDeleteBuffers(1, &vbo);

  // main loop
  bool running = true;
  while(running)
  {
    SDL_Event event = {0};
    while(SDL_PollEvent(&event))
    {
      if (event.type == SDL_EVENT_QUIT)
      {
        running = false;
      }
      if (event.type == SDL_EVENT_WINDOW_RESIZED)
      {
        int width = event.window.data1;
        int height = event.window.data2;
        glViewport(0, 0, width, height);
      }
      else if(event.type == SDL_EVENT_KEY_DOWN)
      {
        if (event.key.key == SDLK_ESCAPE)
        {
          running = false;
        }
      }
    }

    glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT);

    glUseProgram(program_id);
    glBindVertexArray(vao);
    glDrawArrays(GL_TRIANGLES, 0, 6);
    glBindVertexArray(0);
    glUseProgram(0);

    SDL_GL_SwapWindow(window);
  }
  glDeleteVertexArrays(1, &vao);
  glDeleteProgram(program_id);

  SDL_GL_DestroyContext(gl_context);
  SDL_DestroyWindow(window);
  SDL_Quit();

  return 0;
}

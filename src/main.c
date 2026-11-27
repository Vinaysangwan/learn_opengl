#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#include <SDL3/SDL.h>
#include <glad/gl.h>

#include "utils.h"
#include "shader.h"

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
  // init sdl
  if (!SDL_Init(SDL_INIT_VIDEO))
  {
    printf("Failed to Init SDL: %s\n", SDL_GetError());
    return -1;
  }

  SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 4);
  SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 3);
  SDL_GL_SetAttribute(SDL_GL_CONTEXT_PROFILE_MASK, SDL_GL_CONTEXT_PROFILE_CORE);
  SDL_GL_SetAttribute(SDL_GL_CONTEXT_FLAGS, SDL_GL_CONTEXT_DEBUG_FLAG);

  // create window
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

  // init glad
  if (!gladLoadGL((GLADloadfunc)SDL_GL_GetProcAddress))
  {
    printf("Failed to Load OpenGL\n");
    SDL_GL_DestroyContext(gl_context);
    SDL_DestroyWindow(window);
    SDL_Quit();
    return -1;
  }
  glViewport(0, 0, WINDOW_WIDTH, WINDOW_HEIGHT);

  // gl enable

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

  // init shader
  Shader shader = shader_create("assets/shaders/shader.vs", "assets/shaders/shader.fs");

  float vertices[] = {
        // Pos          
    -0.5f , 0.5f , 0.0f,
    -0.5f , -0.5f, 0.0f,
     0.5f , -0.5f, 0.0f,
     0.5f , 0.5f , 0.0f,
  };

  unsigned int indices[] = {
    0, 1, 3,
    3, 1, 2
  };

  GLuint vao;
  glGenVertexArrays(1, &vao);
  glBindVertexArray(vao);

  GLuint vbo;
  {
    glGenBuffers(1, &vbo);
    glBindBuffer(GL_ARRAY_BUFFER, vbo);
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);

    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 0, (void*)0);
    glEnableVertexAttribArray(0);
  }

  GLuint ebo;
  {
    glGenBuffers(1, &ebo);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, ebo);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(indices), indices, GL_STATIC_DRAW);
  }

  glBindVertexArray(0);
  glBindBuffer(GL_ARRAY_BUFFER, 0);
  glDeleteBuffers(1, &vbo);

  // get uniform location
  shader_use(&shader);
  GLint uniform_color_location = shader_get_location(&shader, "u_color");
  shader_stop();

  // main loop
  bool line_mode = false;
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
        else if (event.key.key == SDLK_SPACE)
        {
          line_mode = !line_mode;
          glPolygonMode(GL_FRONT_AND_BACK, line_mode ? GL_LINE : GL_FILL);
        }
      }
    }

    glClearColor(0.2f, 0.3f, 0.3f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT);

    double secs = (double)SDL_GetTicks() / SDL_MS_PER_SECOND;
    float r = (float)sin(secs) * 0.5f + 0.5f;
    float g = (float)cos(secs) * 0.5f + 0.5f;

    shader_use(&shader);
    glUniform4f(uniform_color_location, r, g, 0.0f, 1.0f);
    
    glBindVertexArray(vao);
    glDrawElements(GL_TRIANGLES, sizeof(indices) / sizeof(unsigned int), GL_UNSIGNED_INT, NULL);
    glBindVertexArray(0);
    shader_stop();

    SDL_GL_SwapWindow(window);
  }

  // cleanup
  glDeleteVertexArrays(1, &vao);
  glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, 0);
  glDeleteBuffers(1, &ebo);
  shader_cleanup(&shader);

  SDL_GL_DestroyContext(gl_context);
  SDL_DestroyWindow(window);
  SDL_Quit();

  return 0;
}

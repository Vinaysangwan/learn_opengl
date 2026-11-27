#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#include <glad/gl.h>
#include <SDL3/SDL.h>
#include <SDL3_image/SDL_image.h>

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

  // create gl context
  SDL_GLContext gl_context = SDL_GL_CreateContext(window);
  if (!gl_context)
  {
    printf("Failed to Create glContext: %s\n", SDL_GetError());
    SDL_DestroyWindow(window);
    SDL_Quit();
    return -1;
  }
  SDL_GL_SetSwapInterval(1);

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

  // shader init
  Shader shader = shader_create("assets/shaders/shader.vs", "assets/shaders/shader.fs");

  float vertices[] = {
    // positions            // colors          // UV
    -0.5f,  0.5f, 0.0f,   1.0f, 1.0f, 0.0f,   0.0f, 0.0f,     // top left 
    -0.5f, -0.5f, 0.0f,   0.0f, 0.0f, 1.0f,   0.0f, 1.0f,     // bottom left
     0.5f, -0.5f, 0.0f,   0.0f, 1.0f, 0.0f,   1.0f, 1.0f,     // bottom right
     0.5f,  0.5f, 0.0f,   1.0f, 0.0f, 0.0f,   1.0f, 0.0f,     // top right
  };

  unsigned int indices[] = {
    0, 1, 3,
    3, 1, 2
  };

  // Surfaces init
  SDL_Surface* loaded_surface = IMG_Load("assets/textures/wall.jpg");
  if (!loaded_surface)
  {
    SDL_Log("Failed to Load Surface: %s", SDL_GetError());
    return -1;
  }

  SDL_Surface* surface = SDL_ConvertSurface(loaded_surface, SDL_PIXELFORMAT_RGBA32);
  SDL_DestroySurface(loaded_surface);
  if (!surface)
  {
    SDL_Log("Failed to Convert Surface: %s", SDL_GetError());
    return -1;
  }

  // textures init
  GLuint texture_id;
  glGenTextures(1, &texture_id);
  glBindTexture(GL_TEXTURE_2D, texture_id);

  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

  glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, surface->w, surface->h, 0, GL_RGBA, GL_UNSIGNED_BYTE, surface->pixels);
  glGenerateMipmap(GL_TEXTURE_2D);

  glBindTexture(GL_TEXTURE_2D, 0);
  SDL_DestroySurface(surface);

  // buffer init
  GLuint vao;
  glGenVertexArrays(1, &vao);
  glBindVertexArray(vao);

  GLuint vbo;
  {
    glGenBuffers(1, &vbo);
    glBindBuffer(GL_ARRAY_BUFFER, vbo);
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);

    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void *)0);
    glEnableVertexAttribArray(0);

    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void *)(3 * sizeof(float)));
    glEnableVertexAttribArray(1);

    glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void *)(6 * sizeof(float)));
    glEnableVertexAttribArray(2);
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

  // main loop
  bool line_mode = false;
  const float speed_x = 0.02f;
  float offset_x = 0.0f;
  float offset_y = 0.0f;

  bool running = true;
  while(running)
  {
    // event loop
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
        switch (event.key.key)
        {
        case SDLK_ESCAPE:
        {
          running = false;
        } break;

        case SDLK_SPACE:
        {
          line_mode = !line_mode;
          glPolygonMode(GL_FRONT_AND_BACK, line_mode ? GL_LINE : GL_FILL);

        } break;
        }
      }
    }

    // update
    const bool* key_state = SDL_GetKeyboardState(NULL);
    if (key_state[SDL_SCANCODE_A])
    {
      offset_x -= speed_x;
    }
    if (key_state[SDL_SCANCODE_D])
    {
      offset_x += speed_x;
    }
    if (key_state[SDL_SCANCODE_S])
    {
      offset_y -= speed_x;
    }
    if (key_state[SDL_SCANCODE_W])
    {
      offset_y += speed_x;
    }

    // render
    glClearColor(0.2f, 0.3f, 0.3f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT);

    shader_use(&shader);
    shader_set_float(&shader, "u_offset_x", offset_x);
    shader_set_float(&shader, "u_offset_y", offset_y);
    
    glActiveTexture(GL_TEXTURE0);    
    glBindTexture(GL_TEXTURE_2D, texture_id);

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
  glDeleteTextures(1, &texture_id);

  shader_cleanup(&shader);

  SDL_GL_DestroyContext(gl_context);
  SDL_DestroyWindow(window);
  SDL_Quit();

  return 0;
}

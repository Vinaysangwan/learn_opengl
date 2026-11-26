#include <stdio.h>
#include <SDL3/SDL.h>
#include <glad/gl.h>

#define WINDOW_WIDTH 1200
#define WINDOW_HEIGHT 720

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
    SDL_WINDOW_OPENGL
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
  SDL_GL_SetSwapInterval(1);

  if (!gladLoadGL((GLADloadfunc)SDL_GL_GetProcAddress))
  {
    printf("Failed to Load OpenGL\n");
    SDL_GL_DestroyContext(gl_context);
    SDL_DestroyWindow(window);
    SDL_Quit();
    return -1;
  }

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
      else if(event.type == SDL_EVENT_KEY_DOWN)
      {
        if (event.key.key == SDLK_ESCAPE)
        {
          running = false;
        }
      }
    }

    glClearColor(1.0f, 1.f, 1.0f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT);

    SDL_GL_SwapWindow(window);
  }

  SDL_GL_DestroyContext(gl_context);
  SDL_DestroyWindow(window);
  SDL_Quit();

  return 0;
}

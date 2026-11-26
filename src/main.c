#include <stdio.h>
#include <SDL3/SDL.h>

int main()
{
  if (!SDL_Init(SDL_INIT_VIDEO))
  {
    printf("Failed to Init SDL\n");
    return -1;
  }

  printf("Hello SDL");

  return 0;
}

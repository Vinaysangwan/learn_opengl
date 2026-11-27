include(FetchContent)

set(BUILD_SHARED_LIBS      OFF CACHE BOOL "" FORCE)
set(SDLIMAGE_SAMPLES       OFF CACHE BOOL "" FORCE)
set(SDLIMAGE_TESTS         OFF CACHE BOOL "" FORCE)
set(SDLIMAGE_INSTALL       OFF CACHE BOOL "" FORCE)
set(SDLIMAGE_VENDORED      ON  CACHE BOOL "" FORCE)
set(SDLIMAGE_DEPS_SHARED   OFF CACHE BOOL "" FORCE)
set(SDLIMAGE_AVIF          OFF CACHE BOOL "" FORCE)

FetchContent_Declare(
  SDL_image
  GIT_REPOSITORY  https://github.com/libsdl-org/SDL_image.git
  GIT_TAG         release-3.4.8
  GIT_SHALLOW     TRUE
)

FetchContent_MakeAvailable(SDL_image)

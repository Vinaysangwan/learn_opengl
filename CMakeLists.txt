cmake_minimum_required(VERSION 3.28)
project(LearnOpenGL LANGUAGES C)

set(CMAKE_C_STANDARD 23)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_SOURCE_DIR})

find_package(OpenGL REQUIRED)

file(GLOB_RECURSE SRC_FILES CONFIGURE_DEPENDS
  src/*.c
  src/*.h
)

set(BUILD_SHARED_LIBS OFF CACHE BOOL "" FORCE)

include(cmake/glad.cmake)
include(cmake/SDL3.cmake)
include(cmake/SDL_image.cmake)

add_executable(${PROJECT_NAME} ${SRC_FILES})

target_include_directories(${PROJECT_NAME} PRIVATE
  src
)

target_link_libraries(${PROJECT_NAME} PRIVATE
  glad_gl_core_43
  OpenGL::GL
  SDL3::SDL3
  SDL3_image::SDL3_image
)

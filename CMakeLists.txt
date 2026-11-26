cmake_minimum_required(VERSION 3.28)
project(LearnOpenGL LANGUAGES C)

set(CMAKE_C_STANDARD 23)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_SOURCE_DIR})

file(GLOB_RECURSE SRC_FILES CONFIGURE_DEPENDS
  src/*.c
  src/*.h
)

if(NOT MSVC)
  add_compile_options(-ffunction-sections -fdata-sections)
endif()

include(FetchContent)
include(cmake/SDL3.cmake)

FetchContent_MakeAvailable(SDL3)

add_executable(${PROJECT_NAME} ${SRC_FILES})

target_include_directories(${PROJECT_NAME} PRIVATE
  src
)

target_link_libraries(${PROJECT_NAME} PRIVATE
  SDL3::SDL3
)

if(MSVC)
  target_link_options(${PROJECT_NAME} PRIVATE /OPT:REF /OPT:ICF)
elseif(APPLE)
  target_link_options(${PROJECT_NAME} PRIVATE -Wl,-dead_strip)
else()
  target_link_options(${PROJECT_NAME} PRIVATE -Wl,--gc-sections)
endif()

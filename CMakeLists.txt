cmake_minimum_required(VERSION 3.16)
project(FASTagram VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
if(NOT CMAKE_BUILD_TYPE)
  set(CMAKE_BUILD_TYPE Release)
endif()

# raylib: use an installed copy if there is one, otherwise download version 5.0.
find_package(raylib 5.0 QUIET)
if(NOT raylib_FOUND)
  include(FetchContent)
  set(BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
  FetchContent_Declare(raylib GIT_REPOSITORY https://github.com/raysan5/raylib.git GIT_TAG 5.0)
  FetchContent_MakeAvailable(raylib)
endif()

# One folder per layer: core -> models -> services -> ui -> app (a layer only includes lower layers).
file(GLOB_RECURSE FASTAGRAM_SOURCES CONFIGURE_DEPENDS
  src/core/*.cpp src/models/*.cpp src/services/*.cpp src/ui/*.cpp src/app/*.cpp)

add_executable(fastagram ${FASTAGRAM_SOURCES})
target_include_directories(fastagram PRIVATE src)
target_link_libraries(fastagram PRIVATE raylib)
if(MSVC)
  target_compile_options(fastagram PRIVATE /W4)
else()
  target_compile_options(fastagram PRIVATE -Wall -Wextra)
endif()

# The program looks for resources/ and data/ beside the executable.
add_custom_command(TARGET fastagram POST_BUILD
  COMMAND ${CMAKE_COMMAND} -E copy_directory ${CMAKE_SOURCE_DIR}/resources $<TARGET_FILE_DIR:fastagram>/resources
  COMMAND ${CMAKE_COMMAND} -E make_directory $<TARGET_FILE_DIR:fastagram>/data)

# Headless tests for the logic layers (no window needed):  cmake --build build --target fastagram_tests
file(GLOB_RECURSE FASTAGRAM_LOGIC_SOURCES CONFIGURE_DEPENDS src/core/*.cpp src/models/*.cpp src/services/*.cpp)
add_executable(fastagram_tests EXCLUDE_FROM_ALL tests/test_main.cpp ${FASTAGRAM_LOGIC_SOURCES})
target_include_directories(fastagram_tests PRIVATE src)
if(NOT MSVC)
  target_compile_options(fastagram_tests PRIVATE -Wall -Wextra)
endif()

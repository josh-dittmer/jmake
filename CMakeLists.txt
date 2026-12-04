cmake_minimum_required(VERSION 3.10)
project(jmake)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# Add sources
file(GLOB_RECURSE sources   src/*.cpp src/*.tpp src/*.h)

# Set target definitions
add_executable(jmake ${sources})

# Compiler flags
target_compile_options(jmake PUBLIC -g -std=c++26 -Wall -Werror -freflection -ftemplate-backtrace-limit=100)

# Allow include files relative to root to be targeted with <>
target_include_directories(jmake PUBLIC src)

# Copy resources to the build directory. `make resources` refreshes them
# without reconfiguring.
add_custom_target(resources
    COMMAND ${CMAKE_COMMAND} -E copy_directory
            ${CMAKE_SOURCE_DIR}/resources
            ${CMAKE_BINARY_DIR}/resources
    COMMENT "Copy resources"
)
add_dependencies(jmake resources)

# Add dependencies
include(FetchContent)

FetchContent_Declare(
  glaze
  GIT_REPOSITORY https://github.com/stephenberry/glaze.git
  GIT_TAG main
  GIT_SHALLOW TRUE
)

set(glaze_ENABLE_REFLECTION26 ON)
FetchContent_MakeAvailable(glaze)

target_link_libraries(${PROJECT_NAME} PRIVATE glaze::glaze)
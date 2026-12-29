# Checking requirement for CMake
cmake_minimum_required(VERSION 3.26)

project(Game LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# SDL3, SDL3_image and SDL3_mixer.
# With Conan (see conanfile.txt and run.sh), Conan's toolchain file tells CMake where they are.
# Without Conan, point CMake at your own copies, e.g. -DCMAKE_PREFIX_PATH=$(brew --prefix)
find_package(SDL3 REQUIRED CONFIG)
find_package(SDL3_image REQUIRED CONFIG)
find_package(SDL3_mixer REQUIRED CONFIG)

# Source files
file(GLOB SOURCES CONFIGURE_DEPENDS "src/*.cpp")

# Building the executable file
add_executable(game main.cpp ${SOURCES})

# The include folder holds every header
target_include_directories(game PRIVATE include)

target_link_libraries(game PRIVATE
    SDL3::SDL3
    SDL3_image::SDL3_image
    SDL3_mixer::SDL3_mixer
)

# Copy the assets folder next to the executable.
# VERBATIM handles paths containing spaces or special characters on every platform.
add_custom_target(copy_assets
    COMMAND ${CMAKE_COMMAND} -E copy_directory_if_different
            ${CMAKE_CURRENT_LIST_DIR}/assets
            ${CMAKE_CURRENT_BINARY_DIR}/assets
    COMMENT "Copying assets into build folder"
    VERBATIM
)

add_dependencies(game copy_assets)
#!/bin/sh
# 1. Let Conan download or build SDL3, SDL3_image and SDL3_mixer (slow only the first time)
conan install . --output-folder=build --build=missing -s build_type=Release

# 2. Configure, using Conan's toolchain so CMake can find them
cmake -S . -B build -DCMAKE_TOOLCHAIN_FILE=build/conan_toolchain.cmake -DCMAKE_BUILD_TYPE=Release

# 3. Build
cmake --build build
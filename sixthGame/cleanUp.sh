#!/bin/sh
# Remove everything the build makes, so the next ./run.sh starts from nothing.
# Your code, assets and conanfile.txt are never touched.
#
#   ./cleanUp.sh          clean this game's folder
#   ./cleanUp.sh --conan  also empty Conan's cache (every project's SDL; slow to rebuild)

set -e                 # stop at the first command that fails
cd "$(dirname "$0")"   # work in the folder this script is in, wherever it was started from

# What the build creates: CMake and Conan's output, the packaged game,
# the presets file Conan writes next to CMakeLists.txt, and macOS's .DS_Store files
for item in build dist CMakeUserPresets.json; do
    if [ -e "$item" ]; then
        rm -rf -- "$item"
        echo "removed $item"
    fi
done
find . -name .DS_Store -type f -delete

if [ "$1" = "--conan" ]; then
    conan remove "*" --confirm
    echo "emptied Conan's cache: the next ./run.sh downloads or builds SDL again"
fi

echo "clean"
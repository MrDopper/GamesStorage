#pragma once
#include <SDL3/SDL.h>
#include <string>

// The full path of a file the game ships with, wherever the game was started from.
// `relative` is the path inside the game's folder, e.g. "assets/grass.png".
inline std::string assetPath(const std::string &relative)
{
    // The folder the game's executable is in, ending with a slash.
    // SDL keeps this string itself: don't free it.
    const char *base = SDL_GetBasePath();
    if (base == nullptr)
    {
        return relative; // SDL couldn't tell: fall back to the folder we were started from
    }
    return std::string(base) + relative;
}
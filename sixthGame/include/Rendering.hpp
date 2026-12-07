#pragma once

#include <SDL3/SDL.h>

// Fill a rectange with a colour
namespace Rendering
{
    void drawRect(SDL_Renderer *renderer, const SDL_FRect &rect, const SDL_Color &colour);
}
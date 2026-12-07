#include "Rendering.hpp"

void Rendering::drawRect(SDL_Renderer *renderer, const SDL_FRect &rect, const SDL_Color &colour)
{
    SDL_SetRenderDrawColor(renderer, colour.r, colour.g, colour.b, colour.a);
    SDL_RenderFillRect(renderer, &rect);
}
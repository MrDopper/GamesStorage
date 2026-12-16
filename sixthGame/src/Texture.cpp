#include "Texture.hpp"
#include <SDL3_image/SDL_image.h>

// Helpers inside this namespace are local to this source file
namespace
{
    texturePtr loadTexture(SDL_Renderer *renderer, const char *path)
    {
        // texture variable takes ownership of the loaded texture.
        texturePtr texture{IMG_LoadTexture(renderer, path)};

        if (!texture)
        {
            SDL_Log("Couldn't load %s: %s", path, SDL_GetError());
        }
        return texture;
    }
}

bool loadTextures(SDL_Renderer *renderer, Texture &t)
{
    t.grass = loadTexture(renderer, "assets/grass.png");
    t.holeBack = loadTexture(renderer, "assets/hole_back.png");
    t.holeFront = loadTexture(renderer, "assets/hole_front.png");
    t.mole = loadTexture(renderer, "assets/mole.png");
    t.moleBonked = loadTexture(renderer, "assets/moleBonked.png");
    t.mallet = loadTexture(renderer, "assets/mallet.png");
    t.star = loadTexture(renderer, "assets/star.png");
    t.title = loadTexture(renderer, "assets/title.png");
    t.timesUp = loadTexture(renderer, "assets/timesUp.png");
    t.screenCrack = loadTexture(renderer, "assets/screen_crack.png");
    return t.grass && t.holeFront && t.holeBack &&
    t.mole && t.mallet && t.moleBonked && t.star &&
    t.title && t.timesUp && t.screenCrack;
}

void destroyTextures(Texture &textures)
{
    // Clear all the texture by replacing with empty pointers
    textures = Texture{};
}

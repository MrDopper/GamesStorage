#pragma once
#include "SDL3/SDL.h"
#include "memory"
// Tells unique_ptr how to release an SDL Texture
struct TextureDestroy
{
    // This function will stop if there is any exeception
    void operator()(SDL_Texture *texture) const noexcept
    {
        SDL_DestroyTexture(texture);
    }
};

// A short name for smart-pointer
using texturePtr = std::unique_ptr<SDL_Texture, TextureDestroy>;

struct Texture
{
    texturePtr grass{};
    texturePtr mole{};
    texturePtr holeBack{};
    texturePtr holeFront{};
    texturePtr mallet{};
    texturePtr star{};
    texturePtr moleBonked{};
    texturePtr timesUp{};
    texturePtr title{};
    texturePtr screenCrack{};
    texturePtr bossRoar{};
    texturePtr bossIdle{};
    texturePtr bossStun{};
    texturePtr bossHurt{};
    texturePtr bossDefeat{};
    texturePtr bossBeat{};
    texturePtr handRest{};
    texturePtr handStun{};
    texturePtr handAttack{};
    texturePtr handWarning{};
    texturePtr circle[8]{};
    texturePtr eval[4]{};
    texturePtr approach{};
    texturePtr trailDot{};
};
// Checking if the texture is loadable
bool loadTextures(SDL_Renderer *renderer, Texture &t);

void destroyTextures(Texture &textures);

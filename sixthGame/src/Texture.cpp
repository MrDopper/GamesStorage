#include "Texture.hpp"
#include "string"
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
    t.bossRoar = loadTexture(renderer, "assets/king_roar.png");
    t.bossIdle = loadTexture(renderer, "assets/king_idle.png");
    t.bossBeat = loadTexture(renderer, "assets/king_beat.png");
    t.bossDefeat = loadTexture(renderer, "assets/king_defeated.png");
    t.bossStun = loadTexture(renderer, "assets/king_stunned.png");
    t.bossHurt = loadTexture(renderer, "assets/king_hurt.png");
    t.handRest = loadTexture(renderer, "assets/hand_rest.png");
    t.handStun = loadTexture(renderer, "assets/hand_dizzy.png");
    t.handAttack = loadTexture(renderer, "assets/hand_slam.png");
    t.handWarning = loadTexture(renderer, "assets/hand_warning.png");
    t.approach = loadTexture(renderer, "assets/hit-circles/approach.png");
    bool circleLoaded = true;
    bool judgment = true;
    for (int i = 0; i < 8; i++)
    {
        std::string path = "assets/hit-circles/circle_" + std::to_string(i + 1) + ".png";
        t.circle[i] = loadTexture(renderer, path.c_str());
        if (!t.circle[i])
        {
            circleLoaded = false;
        }
    }

    return t.grass && t.holeFront && t.holeBack &&
           t.mole && t.mallet && t.moleBonked && t.star &&
           t.title && t.timesUp && t.screenCrack && t.bossRoar &&
           t.bossBeat && t.bossDefeat && t.bossHurt && t.bossIdle &&
           t.bossStun && t.handAttack && t.handRest && t.handWarning &&
           t.approach && circleLoaded && t.handStun;
}

void destroyTextures(Texture &textures)
{
    // Clear all the texture by replacing with empty pointers
    textures = Texture{};
}

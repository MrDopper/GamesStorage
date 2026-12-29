#include "Texture.hpp"
#include "Path.hpp"
#include "string"
#include <SDL3_image/SDL_image.h>

// Helpers inside this namespace are local to this source file
namespace
{
    texturePtr loadTexture(SDL_Renderer *renderer, const char *path)
    {
        std::string fullPath = assetPath(path); // look next to the game, not where it was started from
        texturePtr texture{IMG_LoadTexture(renderer, fullPath.c_str())};
        if (!texture)
        {
            SDL_Log("Couldn't load %s: %s", path, SDL_GetError());
        }
        return texture;
    }
}

bool loadTextures(SDL_Renderer *renderer, Texture &t)
{
    t.grass = loadTexture(renderer, "assets/entity/grass.png");
    t.holeBack = loadTexture(renderer, "assets/entity/hole_back.png");
    t.holeFront = loadTexture(renderer, "assets/entity/hole_front.png");
    t.mole = loadTexture(renderer, "assets/entity/mole.png");
    t.moleBonked = loadTexture(renderer, "assets/entity/moleBonked.png");
    t.mallet = loadTexture(renderer, "assets/entity/mallet.png");
    t.star = loadTexture(renderer, "assets/entity/star.png");
    t.title = loadTexture(renderer, "assets/entity/title.png");
    t.timesUp = loadTexture(renderer, "assets/entity/timesUp.png");
    t.screenCrack = loadTexture(renderer, "assets/entity/screen_crack.png");
    t.bossRoar = loadTexture(renderer, "assets/entity/king_roar.png");
    t.bossIdle = loadTexture(renderer, "assets/entity/king_idle.png");
    t.bossBeat = loadTexture(renderer, "assets/entity/king_beat.png");
    t.bossDefeat = loadTexture(renderer, "assets/entity/king_defeated.png");
    t.bossStun = loadTexture(renderer, "assets/entity/king_stunned.png");
    t.bossHurt = loadTexture(renderer, "assets/entity/king_hurt.png");
    t.handRest = loadTexture(renderer, "assets/entity/hand_rest.png");
    t.handStun = loadTexture(renderer, "assets/entity/hand_dizzy.png");
    t.handAttack = loadTexture(renderer, "assets/entity/hand_slam.png");
    t.handWarning = loadTexture(renderer, "assets/entity/hand_warning.png");
    t.approach = loadTexture(renderer, "assets/hit-circles/approach.png");
    t.trailDot = loadTexture(renderer, "assets/hit-circles/trail_dot.png");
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
           t.approach && circleLoaded && t.handStun && t.trailDot;
}

void destroyTextures(Texture &textures)
{
    // Clear all the texture by replacing with empty pointers
    textures = Texture{};
}

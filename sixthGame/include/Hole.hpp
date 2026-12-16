#pragma once
#include <SDL3/SDL.h>
// The five things a mole can be doing
enum class MoleState
{
    Hidden,
    Rising,
    Up,
    Bonked,
    Sinking
};
enum class Phase{
    Whacking, 
    BossIntro,
    BossFight,
    Won, 
    Loss
};
// One hole, and the mole that lives in it
struct Hole
{
    float x = 0.0f; // The hole's top-left corner on screen
    float y = 0.0f;
    MoleState state = MoleState::Hidden;
    float shown = 0.0f;      // How many pixels of the mole are showing
    float timer = 0.0f;      // Seconds left while it's Up or Boned
    float startTimer = 0.0f; // second left on this hole's star
    bool facingLeft = true;  // true to draw the mole flipped
    void updateHole(float delta, float upTime, float risingSpeed = 520.0f);
    SDL_FRect moleRect() const;
};

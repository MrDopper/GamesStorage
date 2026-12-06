#include "Hole.hpp"

namespace
{
    // The moles, and the round
    constexpr float MOLE_MAX_SHOW = 130.0f; // pixels showing when it's fully up
    constexpr float MOLE_W = 120.0f;        // mole.png is 120 to 140
    constexpr float MOLE_OFFSET_X = 40.0f;  // the mole's left edge, from the hole's
    constexpr float MOLE_BASE_Y = 70.0f;    // Its bottom edge, hidden by the lip
};
// RiseSpeed: Pixels per second. going up and down
// Move one mole through its life: up, a wait (or a bonk), and down again
void Hole::updateHole(float delta, float upTime, float risingSpeed)
{
    switch (state)
    {
    case MoleState::Hidden:
        break;

    case MoleState::Rising:
        // Calculate how long the mole stay up.
        shown += risingSpeed * delta;
        // If the mole stays up too long, reset it.
        if (shown >= MOLE_MAX_SHOW)
        {
            shown = MOLE_MAX_SHOW;
            state = MoleState::Rising;
            timer = upTime;
        }
        break;
    // When the mole gets hit, it will remain for a short period and rise down.
    case MoleState::Up:
    case MoleState::Bonked:
        timer -= delta;
        if (timer <= 0.0f)
        {
            state = MoleState::Sinking;
        }
        break;
    case MoleState::Sinking:
        shown -= risingSpeed * delta;
        if (shown < 0.0f)
        {
            shown = 0.0f;
            state = MoleState::Hidden;
        }
        break;
    default:
        SDL_Log("Cannot identify the stage: %s", SDL_GetError());
        break;
    }
    if (startTimer > 0.0f)
    {
        startTimer -= delta;
    }
}
// Where the showing part of a hole's mole is, on screen
SDL_FRect Hole::moleRect() const
{
    return {
        x + MOLE_OFFSET_X,       // x
        y + MOLE_BASE_Y - shown, // y
        MOLE_W,                  // width
        shown};                  // Visible height
}

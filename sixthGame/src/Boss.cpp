#include "Boss.hpp"

//----------------------Hands---------------------//
SDL_FRect Hand::handRect() const
{
    return {x, SCREEN_BOTTOM - shown, W, H};
}

void Hand::startRising()
{
    if (state == MoleState::Hidden)
    {
        state = MoleState::Rising;
    }
}

void Hand::update(float delta)
{
    switch (state)
    {
    case MoleState::Hidden:
        break;
    case MoleState::Rising:
        shown += RISING_SPEED * delta;
        if (shown >= MAX_SHOWN)
        {
            shown = MAX_SHOWN;
            state = MoleState::Up;
        }
        break;
    case MoleState::Up:
    case MoleState::Bonked:
    case MoleState::Sinking:
        break;
    }
}

//----------------------Boss----------------------//
void Boss::update(float delta)
{
    switch (state)
    {
    case MoleState::Hidden:
        break;
    case MoleState::Rising:
        shown += RISING_SPEED * delta;
        if (shown >= MAX_SHOWN)
        {
            shown = MAX_SHOWN;
            state = MoleState::Up;
        }
        break;
    case MoleState::Up:
    case MoleState::Bonked:
    case MoleState::Sinking:
        break; // the fight and his defeat come later
    }
}

SDL_FRect Boss::kingRect() const
{
    return {HOLE_X + KING_OFFSET_X,         // x
            HOLE_Y + KING_OFFSET_Y - shown, // y
            KING_W,                         // width
            shown};                         // visible height
}

void Boss::startRising()
{
    if (state == MoleState::Hidden)
    {
        state = MoleState::Rising;
    }
}

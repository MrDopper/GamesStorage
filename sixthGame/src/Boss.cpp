#include "Boss.hpp"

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
        break;
    default:
        SDL_Log("Cannot identify King's stage");
        break;
    }
}

SDL_FRect Boss::king() const
{
    return {x + KING_OFFSET_X,
            y + KING_OFFSET_Y - shown,
            KING_W,
            shown};
}

void Boss::startRising()
{
    if (state == MoleState::Hidden)
    {
        state = MoleState::Rising;
    }
}

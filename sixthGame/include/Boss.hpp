#pragma once
#include "SDL3/SDL.h"
#include "Hole.hpp"
struct Boss
{
    static constexpr float HOLE_X = 260.0f; // (800 - 208) / 2
    static constexpr float HOLE_Y = 320.0f; 
    static constexpr float RISING_SPEED = 260.0f;
    static constexpr float MAX_SHOWN = 320.0f;
    static constexpr float KING_W = 320.0f;
    static constexpr float KING_OFFSET_X = 60.0f;
    static constexpr float KING_OFFSET_Y = 90.0f;
    float shown = 0.0f;
    float x = 0, y = 0;
    MoleState state = MoleState::Hidden;
    SDL_FRect king() const;
    void startRising();
    void update(float delta);
};
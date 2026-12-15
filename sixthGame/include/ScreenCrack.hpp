#pragma once
#include "Rendering.hpp"
#include "algorithm"

struct ScreenCrack
{

    void flash(float second);
    void update(float delta);
    void reset();
    float flashAlpha() const;
    float addCrack();

    static constexpr Uint8 NUMBER_OF_CRACK = 2;
    static constexpr float FAINT = 0.3f;      // how visible the left crack stays
    static constexpr float FADE_SPEED = 1.5f; // how fast the left crack fades, per second

    int crack = 0;
    float flashLength = 0.0f; // How long the flash will last
    float flashTime = 0.0f;   // The duration of the flash
    float leftCrack = 0.0f; //The left handside of the screen
    float rightCrack = 0.0f;  //The right handside of the screen
};
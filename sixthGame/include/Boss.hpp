#pragma once
#include <SDL3/SDL.h>
#include "Hole.hpp"

enum class HandPose
{
    Rest,
    Warning,
    Attack,
    Stun
};

struct Hand
{
    static constexpr float W = 224.0f;
    static constexpr float H = 192.0f;
    static constexpr float MAX_SHOWN = 170.0f;
    static constexpr float RISING_SPEED = 400.0f;
    static constexpr float SCREEN_BOTTOM = 600.0f;

    float x = 0.0f;
    bool flipped = false;
    float shown = 0.0f;
    MoleState state = MoleState::Hidden;
    HandPose pose = HandPose::Rest;
    float poseUntil = 0.0f; // the fight time when an Attack or Stun pose goes back to Rest

    SDL_FRect handRect() const;
    void startRising();
    void update(float delta);
};
//——————————————————————————Boss———————————————————————//
enum class KingPose
{
    Angry,
    Beat,
    Idle,
    Stunned,
    Hurt,
    Defeated
};
// The King Mole: a giant mole that climbs out of the big hole in the middle
struct Boss
{
    // The big hole: the normal hole pictures (200 x 100), drawn bigger
    static constexpr float HOLE_SCALE = 1.4f;
    static constexpr float HOLE_W = 200.0f * HOLE_SCALE;      // 280
    static constexpr float HOLE_H = 100.0f * HOLE_SCALE;      // 140
    static constexpr float HOLE_X = (800.0f - HOLE_W) / 2.0f; // 260: centred on the screen
    static constexpr float HOLE_Y = 320.0f;                   // centred on the middle row

    // The King himself (king_*.png is 320 x 352)
    static constexpr float KING_W = 320.0f;
    static constexpr float MAX_SHOWN = 320.0f;                       // pixels out of the hole when fully up
    static constexpr float RISING_SPEED = 260.0f;                    // pixels per second
    static constexpr float KING_OFFSET_X = (HOLE_W - KING_W) / 2.0f; // -20: centred over the hole
    static constexpr float KING_OFFSET_Y = HOLE_H * 0.7f;            //  98: his bottom edge, behind the lip

    float shown = 0.0f; // how many pixels of the King are out of the hole
    MoleState state = MoleState::Hidden;
    KingPose pose = KingPose::Idle;
    float stunnedUntil = 0.0f; // the fight time when he stops being stunned
    float health = 0.0f;       // what the King has left
    float maxHealth = 0.0f;    // what he started the fight with

    SDL_FRect kingRect() const; // the part of the King that's showing, on screen
    void startRising();
    void startSinking();     // back down into his hole
    void hurt(float amount); // lose health, never below 0
    void update(float delta);
};

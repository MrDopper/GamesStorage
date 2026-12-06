#pragma once
#include "Hole.hpp"
// Use incline to make the object becomes one shared game setting
inline constexpr int HOLE_COLS = 3;
inline constexpr int HOLE_ROWS = 3;
inline constexpr int HOLE_COUNT = HOLE_COLS * HOLE_ROWS;
inline constexpr float ROUND_TIME = 5.0f; // second in a round
inline constexpr float START_SPAWN_GAP = 0.9f; // seconds between moles, at the start
struct Game
{

    Hole holes[HOLE_COUNT]{}; // Set each hole with a default variable. This will allow the function access indivdual holes using their index
    int score = 0;
    float timeLeft = 0.0f;
    float spawnTimer = 0.0f; // seconds until the next mole comes up
    float swingTimer = 0.0f; // seconds left in the mallet's swing
    bool gameOver = false;
    // Put everything hol in its place, send every mole down, and reset
    void reset();
    void updateGame(float delta);
};
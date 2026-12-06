#include "Game.hpp"

namespace
{
    constexpr float FIRST_HOLE_X = 70.0f;
    constexpr float FIRST_HOLE_Y = 176.0f;
    constexpr float HOLE_GAP_X = 230.0f;
    constexpr float HOLE_GAP_Y = 160.0f;
};
void Game::reset()
{
    for (int i = 0; i < HOLE_COUNT; i++)
    {
        // Gives a reference to the actual array element, so changes affect that hole
        Hole &hole = holes[i];
        // Reset the current element to the base variable
        hole = Hole{};
        int col = i % HOLE_COLS;
        int row = i / HOLE_COLS;
        hole.x = FIRST_HOLE_X + col * HOLE_GAP_X;
        hole.y = FIRST_HOLE_Y + row * HOLE_GAP_Y;
        hole.facingLeft = false;
    }
    score = 0;
    timeLeft = ROUND_TIME;
    spawnTimer = START_SPAWN_GAP;
    swingTimer = 0.0f;
    gameOver = false;
}
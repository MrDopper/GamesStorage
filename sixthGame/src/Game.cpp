#include "Game.hpp"
namespace
{
    constexpr float FIRST_HOLE_X = 70.0f;
    constexpr float FIRST_HOLE_Y = 176.0f;
    constexpr float HOLE_GAP_X = 230.0f;
    constexpr float HOLE_GAP_Y = 160.0f;
    constexpr int SPAWN_TRIES = 10; // random holes to try for a new mole
    // The moles, and the round
    constexpr float START_UP_TIME = 1.2f; // how long a mole waits, at the start
    constexpr float END_UP_TIME = 0.45f;  // and by the end of the round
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
    crack.reset();
    king = Boss{}; // back in his hole
    phaseTime = 0.0f;
    phase = Phase::Whacking;
}

void Game::updateGame(float delta)
{
    phaseTime += delta; // tell the compiler how long the first phase last
    // Put the mallet on cooldown
    if (swingTimer > 0.0f)
    {
        swingTimer -= delta;
    }
    // Fade the flash and the crack, during the round and after it
    crack.update(delta);

    // This will make the mole spawn faster when the game close to end
    float progress = 1.0f - timeLeft / ROUND_TIME;
    float upTime = lerp(START_UP_TIME, END_UP_TIME, progress);
    for (int i = 0; i < HOLE_COUNT; i++)
    {
        holes[i].updateHole(delta, upTime);
    }

    switch (phase)
    {
    case Phase::Whacking:
        updateRound(delta);
        break;
    case Phase::BossIntro:
        updateIntro(delta);
        break;
    case Phase::BossFight:
        break;
    case Phase::Won:
    case Phase::Loss:
        return;
    }
    // If first phase ends, return.
    // if (phase != Phase::Whacking)
    // {
    //     return;
    // }
}
void Game::updateRound(float delta)
{
    timeLeft -= delta;
    if (timeLeft <= 0.0f)
    {
        timeLeft = 0.0f;
        phase = Phase::BossIntro;
        phaseTime = 0.0f; // start the intro's stopwatch from zero
        crack.flash(ROUND_END_FLASH);
        crack.addCrack(); // Add first crack on the left of the screen
        return;
    }
    spawnTimer -= delta;
    if (spawnTimer <= 0.0f)
    {
        // When the wait times is up, start spawning moles
        spawnMole();
        float progress = 1.0f - timeLeft / ROUND_TIME;
        spawnTimer = lerp(START_SPAWN_GAP, END_UP_TIME, progress);
    }
}
void Game::updateIntro(float delta)
{
    // Slowly rising
    if (phaseTime >= KING_START)
    {
        king.startRising();
    }
    king.update(delta);
    if (king.state == MoleState::Up)
    {
        phase = Phase::BossFight;
        phaseTime = 0.0f;
    }
}

void Game::spawnMole()
{
    for (int i = 0; i < SPAWN_TRIES; i++)
    {
        // Select a random hole for the mole
        int index = SDL_rand(HOLE_COUNT);
        // Random generate mole
        Hole &hole = holes[index];
        if (hole.state == MoleState::Hidden)
        {
            hole.state = MoleState::Rising;
            hole.facingLeft = (SDL_rand(2) == 0);
            return;
        }
    }
}
bool Game::whack(float mouseX, float mouseY)
{
    // Every click count as a swings, even a miss.
    swingTimer = SWING_TIME;
    // If the game hasn't ended yet.
    if (phase != Phase::Whacking)
    {
        return false;
    }
    SDL_FPoint point = {mouseX, mouseY};
    for (int i = 0; i < HOLE_COUNT; i++)
    {
        Hole &hole = holes[i];
        bool hittable =
            hole.state == MoleState::Rising ||
            hole.state == MoleState::Up;

        SDL_FRect rect = hole.moleRect();
        // Checking: whether the mallet hits the hitbox or not.
        if (hittable && SDL_PointInRectFloat(&point, &rect))
        {
            hole.state = MoleState::Bonked;
            hole.timer = BONK_TIME;
            hole.startTimer = STAR_TIME;
            score += 10;
            return true;
        }
    }
    score -= 10;
    // If the player keep losing point and the point reaches negative the game ends.
    if (score < 0)
    {
        phase = Phase::Loss;
    }
    return false;
}
// True once the King's hole has appeared: not during the round,
// and not in the first seconds of the intro while the last moles sink
bool Game::bossLayout() const
{
    return phase != Phase::Whacking &&
           !(phase == Phase::BossIntro && phaseTime < KING_START);
}

// Return the final stage of the game
bool Game::isOver() const
{
    return phase == Phase::Loss || phase == Phase::Won;
}

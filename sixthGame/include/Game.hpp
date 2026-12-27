#pragma once
#include "Hole.hpp"
#include "ScreenCrack.hpp"
#include "Boss.hpp"
// Use incline to make the object becomes one shared game setting
inline constexpr int HOLE_COLS = 3;
inline constexpr int HOLE_ROWS = 3;
inline constexpr int HOLE_COUNT = HOLE_COLS * HOLE_ROWS;
inline constexpr float ROUND_TIME = 5.0f;         // second in a round
inline constexpr float START_SPAWN_GAP = 0.9f;    // seconds between moles, at the start
inline constexpr float BONK_TIME = 0.35f;         // how long a bonked mole stays dazed.
inline constexpr float STAR_TIME = 0.35f;         // seconds for a star to fade away.
inline constexpr float SWING_TIME = 0.15f;        // seconds for the mallet to swing back.
inline constexpr float ROUND_END_FLASH = 1.5;     // seconds of white flash when time's up
inline constexpr float KING_START = 2.0f;         // The king rises up 2 seconds after the first phase ends.
inline constexpr float TIMES_UP_SHOW = 1.6f;      // seconds the "Time's up!" banner stays
inline constexpr int BOSS_HOLES[] = {0, 2, 3, 5}; // the small holes that stay for the fight
inline constexpr float BPM = 135.0f;              // Song's tempo
inline constexpr float BEAT_TIME = 60.0f / BPM;   // second per beat
inline constexpr float BEAT_POSE = 0.2f;          // switching pose every 0.2 second
inline constexpr float SPAWN_GAP = 1.0f;          // seconds between moles during the boss fight
struct Game
{

    Hole holes[HOLE_COUNT]{}; // Set each hole with a default variable. This will allow the function access indivdual holes using their index
    int score = 0;
    float timeLeft = 0.0f;
    float spawnTimer = 0.0f; // seconds until the next mole comes up
    float swingTimer = 0.0f; // seconds left in the mallet's swing
    float phaseTime = 0.0f;
    Hand hands[2]; // 0 is left, 1 is. right
    Phase phase = Phase::Whacking;
    Boss king{};
    ScreenCrack crack{};
    // Put everything hol in its place, send every mole down, and reset
    void reset();
    void updateGame(float delta);
    // send a mole up out of a random empty hole, if one turns up quickly
    void spawnMole();
    // A number partway from a to b: a when t is 0, and b when t is 1
    /*lerp is short for linear interpolation, finds the number
    that's a fraction t on the way from a to b. When t is 0, the answer is a,
    and when it's 1, the answer is b.
    In between, b - a is the whole distance, t times that is the part
    of it we've convered, and adding a starts up from the right place.

    precondition: Halfway through the round
    lerp(1.2f, 0.55f, 0.5f) is 0.875, so the mole waits for 0.875 seconds
    */
    ///@brief use it to shorten the waiting time and spawning interval as the round progresses.
    float lerp(float a, float b, float t)
    {
        return a + (b - a) * t;
    }
    // Bonk the mole under the mallet, if there is one, and report a hit
    bool whack(float mouseX, float mouseY);
    bool isOver() const; // Read only
    void updateIntro(float delta);
    void updateRound(float delta);
    void updateFight(float delta);
    bool bossLayout() const; // true once the King's hole has appeared
};
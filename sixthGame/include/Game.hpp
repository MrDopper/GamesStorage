#pragma once
#include "Hole.hpp"
#include "ScreenCrack.hpp"
#include "Boss.hpp"
#include "vector"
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
inline constexpr float BAR_TIME = 4.0f * BEAT_TIME;
inline constexpr int SONG_BARS = 64; // bars of fight; later this comes from the song's length
inline constexpr int MAX_CIRCLE = 8;

// —————————————————————————Stages—————————————————————————//
struct Stage
{
    int restBar;             // number of rest before the attack
    int circleCount;         // How many circle attack is currently occur
    float beats[MAX_CIRCLE]; // How many beat circles allow to appear on screen
    float appoarchBeat;      // how many beats early a circle appears
    int attackDamage;        // Health lost when an attack lands
};
inline constexpr int STAGE_COUNT = 3;
inline constexpr Stage STAGES[STAGE_COUNT] = {
    // rest, circles, when in beats, warning, slam damage
    {2, 4, {0, 1, 2, 3}, 2.0f, 45},                         // Stage 1: On beat——1,2,3,4
    {1, 6, {0, 1, 1.5f, 2, 3, 3.5f}, 1.6f, 60},             // Stage 2: Some off-beat——1 & 2 - 3 & 4 -
    {1, 8, {0, 0.5f, 1, 1.5f, 2, 2.5f, 3, 3.5f}, 1.25f, 80} // Stage 3: Every half beat: 1 & 2 & 3 & 4 &
};

// ————————————————————————Attack Pattern———————————————————————//
struct Attack
{
    int warnBar = 0; // the bar the hands turn red
    int hitBar = 0;  // the bar you click the circles
    int stage = 0;   // 0, 1 or 2: a row of STAGES
};
// ————————————————————————Hit Circle———————————————————————//

enum class Performance
{
    None,    // Not click yet
    Bad,     // within 50 ms of the beat
    Good,    // within 100 ms
    Perfect, // within 150 ms
    Miss     // Never click in time
};

struct HitCircle
{
    int hand = 0;   // 0 is left, 1 is right
    float x = 0.0f; // centre on screen
    float y = 0.0f;
    float time = 0.0f; // When to click it, second since the time starts.
    Performance performance = Performance::None;
};
inline constexpr float PERFECT_WINDOW = 0.05f; // within 50 ms of the beat
inline constexpr float GOOD_WINDOW = 0.10f;
inline constexpr float BAD_WINDOW = 0.15f; // Later than this consider a miss
inline constexpr int PERFECT_POINTS = 30;  // points for a Perfect hit on a circle
inline constexpr int GOOD_POINTS = 20;     // points for a Good hit
inline constexpr int BAD_POINTS = 0;       // a Bad hit neither adds nor takes away points

// ———————————————— The King's health, and the song decides the end ————————————————//
inline constexpr float FIGHT_TIME = SONG_BARS * BAR_TIME; // seconds of fight (later: the song's length)
inline constexpr float KING_HEALTH_SHARE = 0.6f;          // his health is 60% of all the circles in the fight
inline constexpr float DAMAGE_PERFECT = 1.0f;             // damage to the King for each kind of hit
inline constexpr float DAMAGE_GOOD = 0.75f;
inline constexpr float DAMAGE_BAD = 0.5f;
inline constexpr float STUN_DAMAGE = 2.0f; // extra damage when he's stunned
inline constexpr float STUN_SHARE = 0.75f;    // hit 75% of an attack's circles to stun the King
inline constexpr float ATTACK_FLASH = 0.15f;  // seconds of white flash when a slam lands
inline constexpr float SLAM_POSE_TIME = 0.5f; // seconds the hands stay slammed down
inline constexpr int SPOT_PER_HAND = 4;
inline constexpr float SPOTS[SPOT_PER_HAND][2] = {{62, 72}, {132, 48}, {176, 104}, {106, 124}}; // SPOTS[4][2] e.g.: SPOTS[1][0] means x is 132 and SPOTS[1][1] means y is 48
inline constexpr float CIRCLE_R = 40.0f;
// ————————————————————————Gameplay———————————————————————//
struct Game
{
    // ———————————————— Attack Plan————————————————————//
    std::vector<Attack> plan; // every attack will be in order
    int nextAttack = 0;       // Check if the next attack is ready
    int lastBar = -1;         // Check if the last attack is registered
    int activateAttack = -1;  // Check if the current attack is occur
    void buildPlan();
    void startAttack(int index);
    void loseScore(int amount); // take points away, never below 0
    void endFight();            // the song is over: decide who won
    void resolveAttack(); // the hit bar is over: stun or slam
    // ——————————————————Hit Circle——————————————————————//
    HitCircle circles[MAX_CIRCLE];
    int circleCount = 0;
    int hits = 0;
    int combo = 0;
    bool hitCircle(float mouseX, float mouseY);

    // ——————————————————————————————————————————————————//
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
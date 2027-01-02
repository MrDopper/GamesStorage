#include "Game.hpp"
#include <cmath>
#include <algorithm>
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

// Which stage a bar of the fight belongs to: each stage is a third of the song
inline int stageAt(int bar, int songBars)
{
    return std::min(STAGE_COUNT - 1, STAGE_COUNT * bar / songBars); // return the progress of the song e.g.: if the song is current bar 10 the stage will be at stage 1.
}
// ———————————————— Attack Plan————————————————————//
// Set Up for the next attack
void Game::buildPlan()
{
    plan.clear();
    int bar = 0;
    while (true)
    {
        int stage = stageAt(bar, songBars);
        bar += STAGES[stage].restBar; // Rest before attack
        if (bar + 1 >= songBars - 1)
        {
            break; // no room for a warning and a hit bar: keep the last bar for the ending
        }
        plan.push_back({bar, bar + 1, stage});
        bar += 2; // past this attack's warning and hit bar
    }

    // The King's health: 60% of every circle in the fight
    int totalCircles = 0;
    for (const Attack &attack : plan)
    {
        totalCircles += STAGES[attack.stage].circleCount;
    }
    king.maxHealth = std::round(totalCircles * KING_HEALTH_SHARE);
    king.health = king.maxHealth;
}
void Game::startAttack(int index)
{
    activateAttack = index;
    const Attack &attack = plan[index]; // only read the address
    const Stage &sg = STAGES[attack.stage];

    circleCount = sg.circleCount;
    hits = 0;                     // each attack counts its own hits
    int recent[3] = {-1, -1, -1}; // The last 3 spots used, so the circle won't overlap
    for (int i = 0; i < circleCount; i++)
    {
        int spot = 0; // Pick one of the 8 spots, 4 spots per hand
        do
        {
            spot = SDL_rand(2 * SPOT_PER_HAND);
        } while (spot == recent[0] || spot == recent[1] || spot == recent[2]);
        recent[i % 3] = spot;
        int hand = spot / SPOT_PER_HAND; // 0 - 3 is right, 4 - 7 is left
        const float *s = SPOTS[spot % SPOT_PER_HAND];
        float spotX = (hand == 0) ? s[0] : Hand::W - s[0];
        HitCircle &hit = circles[i];
        hit = HitCircle{};
        hit.hand = hand;
        hit.x = hands[hand].x + spotX;
        hit.y = Hand::SCREEN_BOTTOM - Hand::MAX_SHOWN + s[1];
        hit.time = (attack.hitBar * 4 + sg.beats[i]) * beatTime;
    }
    for (int i = 0; i < circleCount; i++)
    {
        hands[circles[i].hand].pose = HandPose::Warning; // Both hands turn red
    }
    // Current bar, how many time it has attacked, current stage.
    // SDL_Log("bar %d: attack %d, stage %d", plan[index].warnBar, index, plan[index].stage + 1);
}
// ———————————————————————————Gameplay——————————————————————//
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
    // reset all the entity in hands
    for (int i = 0; i < 2; i++)
    {
        hands[i] = Hand{};
    }
    hands[0].x = 70.0f;
    hands[1].x = 800.0f - 70.0f - Hand::W; // 506
    hands[1].flipped = true;
    score = 0;
    combo = 0; // a new game starts without a combo
    timeLeft = ROUND_TIME;
    spawnTimer = START_SPAWN_GAP;
    swingTimer = 0.0f;
    crack.reset();
    slamCount = 0;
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
        updateFight(delta);
        break;
    case Phase::Won:
        king.update(delta); // he sinks back into his hole
        break;
    case Phase::Loss:
        return;
    }
    // If first phase ends, return.
    // if (phase != Phase::Whacking)
    // {
    //     return;
    // }
}
// ————————————————————Switch stage———————————————————————//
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
void Game::updateFight(float delta)
{
    // The song is over: that's when the fight is decided
    if (fightTime >= fightLength)
    {
        endFight();
        return;
    }

    for (Hand &hand : hands)
    {
        hand.startRising();
        hand.update(delta);
    }
    spawnTimer -= delta;
    if (spawnTimer <= 0.0f)
    {
        spawnMole();
        spawnTimer = SPAWN_GAP;
    }
    float beats = fightTime / beatTime;          // how many beats since the fight began
    float beatPhase = beats - std::floor(beats); // How far is this beat
    if (beatPhase < BEAT_POSE)
    {
        king.pose = KingPose::Beat; // Right on beat
    }
    else
    {
        king.pose = KingPose::Idle; // the rest of the beat
    }
    if (king.health <= 0.0f && king.pose == KingPose::Idle)
    {
        king.pose = KingPose::Hurt; // worn out, but the song isn't over yet
    }
    if (fightTime < king.stunnedUntil)
    {
        king.pose = KingPose::Stunned; // a stun wins over the beat
    }
    // A new bar: is it time to attack?
    int bar = static_cast<int>(std::floor(fightTime / barTime));
    if (bar != lastBar)
    {
        lastBar = bar;
        while (nextAttack < static_cast<int>(plan.size()) && plan[nextAttack].warnBar < bar)
        {
            nextAttack++;
        }
        if (nextAttack < static_cast<int>(plan.size()) && plan[nextAttack].warnBar == bar)
        {
            startAttack(nextAttack);
            nextAttack++;
        }
    }
    if (activateAttack != -1)
    {
        for (int i = 0; i < circleCount; i++)
        {
            HitCircle &c = circles[i];
            if (c.performance == Performance::None && fightTime > c.time + BAD_WINDOW)
            {
                c.performance = Performance::Miss;
                SDL_Log("circle %d: Miss", i + 1);
                combo = 0;
            }
        }
    }
    //// The hit bar is over: the hands go back to rest (step 6 will decide stun or slam here)
    if (activateAttack != -1 && fightTime >= (plan[activateAttack].hitBar + 1) * barTime)
    {
        resolveAttack();
    }

    // Slammed or stunned hands go back to rest when their time is up
    for (Hand &hand : hands)
    {
        bool timed = hand.pose == HandPose::Attack || hand.pose == HandPose::Stun;
        if (timed && fightTime >= hand.poseUntil)
        {
            hand.pose = HandPose::Rest;
        }
    }
}
// The hit bar is over: enough hits stun the King, otherwise his hands slam
void Game::resolveAttack()
{
    const Stage &sg = STAGES[plan[activateAttack].stage];

    // How many hits you need: 75%, rounded up (3 of 4, 5 of 6, 6 of 8)
    int needed = static_cast<int>(std::ceil(circleCount * STUN_SHARE));

    // Which hands had circles in this attack
    bool used[2] = {false, false};
    for (int i = 0; i < circleCount; i++)
    {
        used[circles[i].hand] = true;
    }

    if (hits >= needed)
    {
        // Stun: the hands go dizzy and the King is stunned, for one bar
        for (int h = 0; h < 2; h++)
        {
            if (used[h])
            {
                hands[h].pose = HandPose::Stun;
                hands[h].poseUntil = fightTime + barTime;
            }
        }
        king.stunnedUntil = fightTime + barTime;
        king.hurt(STUN_DAMAGE); // and takes extra damage
    }
    else
    {
        // Slam: the hands come down, the screen flashes and cracks, and you lose health
        for (int h = 0; h < 2; h++)
        {
            if (used[h])
            {
                hands[h].pose = HandPose::Attack;
                hands[h].poseUntil = fightTime + SLAM_POSE_TIME;
            }
        }
        crack.flash(ATTACK_FLASH);
        crack.addCrack(); // the right crack, or nothing if there are two already
        slamCount++;
        loseScore(sg.attackDamage); // more damage in later stages
    }
    activateAttack = -1; // the attack is over
}

void Game::updateIntro(float delta)
{
    king.pose = KingPose::Angry;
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
// ———————————————————————_Spawn Enemies—————————————————————//
void Game::spawnMole()
{
    for (int i = 0; i < SPAWN_TRIES; i++)
    {
        int index = 0;
        // Spawn moles during the boss fight
        if (bossLayout())
        {
            index = BOSS_HOLES[SDL_rand(static_cast<Sint32>(std::size(BOSS_HOLES)))];
        }
        else
        {
            // Select a random hole for the mole
            index = SDL_rand(HOLE_COUNT);
        }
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

// —————————————————————————Action event call—————————————————//
bool Game::hitCircle(float mouseX, float mouseY)
{
    if (activateAttack == -1)
    {
        return false; // No attack happens
    }
    int next = -1; // The first circle, the one has not been hit yet.
    for (int i = 0; i < circleCount; i++)
    {
        if (circles[i].performance == Performance::None)
        {
            next = i;
            break;
        }
    }
    if (next == -1)
    {
        return false; // All of this attack's circle are done
    }
    HitCircle &c = circles[next];
    float dx = mouseX - c.x;
    float dy = mouseY - c.y;
    // Check: dy^2 + dx^2 <= dr^2
    if (dy * dy + dx * dx > CIRCLE_R * CIRCLE_R)
    {
        return false;
    }
    // Check: how far the circle goes
    float error = fightTime - c.time;
    if (error < -BAD_WINDOW)
    {
        return true;
    }
    float off = std::abs(error);
    if (off <= PERFECT_WINDOW)
    {
        c.performance = Performance::Perfect;
        score += PERFECT_POINTS;
    }
    else if (off <= GOOD_WINDOW)
    {
        c.performance = Performance::Good;
        score += GOOD_POINTS;
    }
    else
    {
        c.performance = Performance::Bad;
        score += BAD_POINTS;
    }
    hits++;
    combo++;
    // Every hit hurts the King: a better hit hurts more
    if (c.performance == Performance::Perfect)
    {
        king.hurt(DAMAGE_PERFECT);
    }
    else if (c.performance == Performance::Good)
    {
        king.hurt(DAMAGE_GOOD);
    }
    else
    {
        king.hurt(DAMAGE_BAD);
    }
    SDL_Log("circle %d: %+.0f ms, combo %d, score %d", next + 1, error * 1000.0f, combo, score);
    return true;
}

void Game::startFight(float lengthSeconds, float bpm)
{
    if (bpm <= 0.0f)
    {
        SDL_Log("The fight song has no beat");
        return;
    }
    beatTime = 60.0f / bpm;
    barTime = 4.0f * beatTime;
    fightLength = lengthSeconds;
    songBars = static_cast<int>(std::floor(lengthSeconds / barTime));
    fightTime = 0.0f;
    spawnTimer = SPAWN_GAP;
    buildPlan();
    nextAttack = 0;
    lastBar = -1;
    activateAttack = -1;
}

bool Game::whack(float mouseX, float mouseY)
{
    // Every click count as a swings, even a miss.
    swingTimer = SWING_TIME;
    // Mallet is unusable during the boss intro.
    if (phase != Phase::Whacking && phase != Phase::BossFight)
    {
        return false;
    }
    if (phase == Phase::BossFight && hitCircle(mouseX, mouseY))
    {
        return true;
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
    loseScore(10); // a miss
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

// Take points away. If that would go below zero, stop at 0: the game is over
void Game::loseScore(int amount)
{
    if (score - amount < 0)
    {
        score = 0;           // show 0, never a negative number
        phase = Phase::Loss; // and that's game over
        return;
    }
    score -= amount;
}

// The song is over: if the King has no health left you win, otherwise he survived
void Game::endFight()
{
    if (king.health <= 0.0f)
    {
        phase = Phase::Won;
        king.pose = KingPose::Defeated;
        king.startSinking();
    }
    else
    {
        phase = Phase::Loss;
    }
    phaseTime = 0.0f;
}

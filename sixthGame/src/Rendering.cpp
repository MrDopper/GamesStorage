#include "Rendering.hpp"
#include "algorithm"
#include <cmath>

// Helper Function
// Is this circle on screen right now? From `approach` seconds before its beat until it is hit or missed
static bool circleShowing(const HitCircle &c, float approach, float now)
{
    float ahead = c.time - now;
    return c.performance == Performance::None && ahead <= approach && ahead >= -BAD_WINDOW;
}

void Rendering::drawRect(SDL_Renderer *renderer, const SDL_FRect &rect, const SDL_Color &colour)
{
    SDL_SetRenderDrawColor(renderer, colour.r, colour.g, colour.b, colour.a);
    SDL_RenderFillRect(renderer, &rect);
}

void Rendering::drawHole(SDL_Renderer *renderer, const Texture &t, const Hole &hole)
{
    SDL_FRect holeRect = {hole.x, hole.y, HOLE_W, HOLE_H};
    SDL_RenderTexture(renderer, t.holeBack.get(), nullptr, &holeRect);
    if (hole.shown > 0.0f)
    {
        // Just the top of the mole: the part that's out of the mole
        SDL_FRect dst = hole.moleRect();
        SDL_FRect src = {0.0f,   // Start at the images's left edge
                         0.0f,   // Start at the image's top edge.
                         dst.w,  // copy this much image width
                         dst.h}; // copy this much image height

        bool bonked = hole.state == MoleState::Bonked;
        SDL_Texture *picture = bonked ? t.moleBonked.get() : t.mole.get();
        // Changing face
        SDL_FlipMode flip = hole.facingLeft ? SDL_FLIP_HORIZONTAL : SDL_FLIP_NONE;
        // A quick red flash, just after a hit
        bool flashing = bonked && hole.timer > BONK_TIME - FLASH_TIME;
        if (flashing)
        {
            SDL_SetTextureColorMod(picture, FLASH_TINT.r, FLASH_TINT.g, FLASH_TINT.b);
        }
        SDL_RenderTextureRotated(renderer, picture, &src, &dst, 0.0, nullptr, flip);
        // Reset
        if (flashing)
        {
            SDL_SetTextureColorMod(picture, 255, 255, 255);
        }
    }
    SDL_RenderTexture(renderer, t.holeFront.get(), nullptr, &holeRect);
}

// A framed bar, filled to `fraction` (0 to 1) with `colour`
void Rendering::drawBar(SDL_Renderer *renderer, SDL_FRect frame, float fraction, SDL_Color colour)
{
    SDL_SetRenderDrawColor(renderer, FRAME_COLOUR.r, FRAME_COLOUR.g, FRAME_COLOUR.b, FRAME_COLOUR.a);
    SDL_RenderRect(renderer, &frame);
    SDL_FRect fill = {
        frame.x + BAR_INSET,
        frame.y + BAR_INSET,
        (frame.w - 2.0f * BAR_INSET) * std::clamp(fraction, 0.0f, 1.0f),
        frame.h - 2.0f * BAR_INSET};
    drawRect(renderer, fill, colour);
}

void Rendering::drawhub(SDL_Renderer *renderer, const Texture &t, const Game &game, float viewWidth)
{
    SDL_FRect strip = {0.0f, 0.0f, viewWidth, STRIP_H};
    drawRect(renderer, strip, STRIP_COLOUR);

    float titleW = 0.0f;
    float titleH = 0.0f;
    SDL_GetTextureSize(t.title.get(), &titleW, &titleH);
    SDL_FRect titleRect = {TITLE_X, TITLE_Y, titleW * TITLE_SCALE, titleH * TITLE_SCALE};
    SDL_RenderTexture(renderer, t.title.get(), nullptr, &titleRect);

    SDL_FRect rightBar = {viewWidth - 330.0f, 24.0f, 300.0f, 22.0f};
    if (game.phase == Phase::Whacking)
    {
        drawBar(renderer, rightBar, game.timeLeft / ROUND_TIME, BAR_COLOUR); // time left in the round
    }
    else if (game.phase == Phase::BossFight)
    {
        drawBar(renderer, rightBar, game.fightTime / game.fightLength, BAR_COLOUR); // how far through the song
        SDL_FRect kingBar = {KING_BAR_X, 26.0f, KING_BAR_W, 18.0f};
        drawBar(renderer, kingBar, game.king.health / game.king.maxHealth, KING_BAR_COLOUR); // the King's health
    }
}
void Rendering::drawMallet(SDL_Renderer *renderer, const Texture &t, float mouseX, float mouseY, float swingTimer)
{
    SDL_FRect dst = {
        mouseX - MALLET_HEAD.x,
        mouseY - MALLET_HEAD.y,
        MALLET_SIZE,
        MALLET_SIZE};

    double angle = 0.0;
    if (swingTimer > 0.0f)
    {
        angle = SWING_ANGLE * (swingTimer / SWING_TIME);
    }
    SDL_RenderTextureRotated(renderer, t.mallet.get(), nullptr, &dst, angle, &MALLET_PIVOT, SDL_FLIP_NONE);
}

void Rendering::drawTimesUp(SDL_Renderer *renderer, const Texture &t, float viewWidth, float viewHeight)
{
    SDL_FRect everything = {0.0f, 0.0f, viewWidth, viewHeight};
    Rendering::drawRect(renderer, everything, DIM_COLOUR);

    float w = 0.0f;
    float h = 0.0f;
    SDL_GetTextureSize(t.timesUp.get(), &w, &h);
    SDL_FRect dst = {(viewWidth - w) / 2.0f, (viewHeight - h) / 2.0f, w, h};
    SDL_RenderTexture(renderer, t.timesUp.get(), nullptr, &dst);
}

void Rendering::drawStar(SDL_Renderer *renderer, const Texture &t, const Hole &hole)
{
    if (hole.startTimer <= 0.0f)
    {
        return;
    }
    float life = hole.startTimer / STAR_TIME;
    float size = STAR_SIZE * (1.0f + STAR_GROWTH * (1.0f - life));
    float centerX = hole.x + HOLE_W / 2;
    float centerY = hole.y + STAR_Y;
    SDL_FRect dst = {
        centerX - size / 2.0f,
        centerY - size / 2.0f,
        size,
        size};
    SDL_SetTextureAlphaMod(t.star.get(), static_cast<Uint8>(255.0f * life)); // Make the stars become transparent
    SDL_RenderTexture(renderer, t.star.get(), nullptr, &dst);
    SDL_SetTextureAlphaMod(t.star.get(), 255); // Reset the star
}

void Rendering::drawCrackScreen(SDL_Renderer *renderer, const Texture &t, const ScreenCrack &crack, float viewWidth, float viewHeight)
{
    SDL_FRect screen = {0.0f, 0.0f, viewWidth, viewHeight};
    if (crack.leftCrack > 0)
    {
        SDL_SetTextureAlphaMod(t.screenCrack.get(), static_cast<Uint8>(255.0f * crack.leftCrack));
        SDL_RenderTexture(renderer, t.screenCrack.get(), nullptr, &screen);
    }
    if (crack.rightCrack > 0)
    {
        SDL_SetTextureAlphaMod(t.screenCrack.get(), static_cast<Uint8>(255.0f * crack.rightCrack));
        SDL_RenderTextureRotated(renderer, t.screenCrack.get(), nullptr, &screen, 0.0, nullptr, SDL_FLIP_HORIZONTAL);
    }
    // Turn the flash then slowly turn it off
    if (crack.flashAlpha() > 0)
    {
        SDL_Color flashBang = {255, 255, 255, static_cast<Uint8>(crack.flashAlpha() * 255)};
        drawRect(renderer, screen, flashBang);
    }
    SDL_SetTextureAlphaMod(t.screenCrack.get(), 255);
}

void Rendering::drawFrame(SDL_Renderer *renderer, const Texture &t, const Game &game, float mouseX, float mouseY, float viewWidth, float viewHeight)
{
    // Background
    SDL_RenderTextureTiled(
        renderer, t.grass.get(), nullptr, 1.0f, nullptr);

    // Draw all holes before drawing their effects.
    if (game.bossLayout())
    {
        // Only the holes that stay, then the King in the middle
        for (int i : BOSS_HOLES)
        {
            drawHole(renderer, t, game.holes[i]);
        }
        drawBoss(renderer, t, game.king);
        for (const Hand &hand : game.hands)
        {
            drawHand(renderer, t, hand);
        }
    }
    else
    {
        // The normal round: every hole
        for (const Hole &hole : game.holes)
        {
            drawHole(renderer, t, hole);
        }
    }

    for (const Hole &hole : game.holes)
    {
        drawStar(renderer, t, hole);
    }

    drawhub(renderer, t, game, viewWidth);

    // "Time's up!" shows for the first moments of the intro, then gets out of the King's way
    if (game.phase == Phase::BossIntro && game.phaseTime < TIMES_UP_SHOW)
    {
        drawTimesUp(renderer, t, viewWidth, viewHeight);
    }

    drawCrackScreen(renderer, t, game.crack, viewWidth, viewHeight);
    drawCircles(renderer, t, game);
    // The cursor appears above the other layers.
    drawMallet(renderer, t, mouseX, mouseY, game.swingTimer);
}

void Rendering::updateTitle(SDL_Window *window, const Game &game)
{
    std::string title = "Whack-a-mole      Score:" + std::to_string(game.score);
    if (game.isOver())
    {
        title += "      (Press R to play again)";
    }
    SDL_SetWindowTitle(window, title.c_str());
}
// The picture for each of the King's poses
// This function is private and only available inside rendering.cpp
static SDL_Texture *kingPicture(const Texture &t, KingPose pose)
{
    switch (pose)
    {
    case KingPose::Angry:
        return t.bossRoar.get();
    case KingPose::Beat:
        return t.bossBeat.get();
    case KingPose::Idle:
        return t.bossIdle.get();
    case KingPose::Stunned:
        return t.bossStun.get();
    case KingPose::Hurt:
        return t.bossHurt.get();
    case KingPose::Defeated:
        return t.bossDefeat.get();
    }
    return t.bossIdle.get(); // Never reach but better to be safe than sorry
}

void Rendering::drawBoss(SDL_Renderer *renderer, const Texture &t, const Boss &boss)
{
    SDL_FRect holeRect = {Boss::HOLE_X, Boss::HOLE_Y, Boss::HOLE_W, Boss::HOLE_H};
    SDL_RenderTexture(renderer, t.holeBack.get(), nullptr, &holeRect);
    if (boss.shown > 0)
    {
        SDL_FRect dst = boss.kingRect();
        SDL_FRect src = {0.0f, 0.0f, dst.w, dst.h};
        SDL_RenderTexture(renderer, kingPicture(t, boss.pose), &src, &dst);
    }
    SDL_RenderTexture(renderer, t.holeFront.get(), nullptr, &holeRect);
}

static SDL_Texture *handPose(const Texture &t, HandPose pose)
{
    switch (pose)
    {
    case HandPose::Rest:
        return t.handRest.get();
    case HandPose::Attack:
        return t.handAttack.get();
    case HandPose::Warning:
        return t.handWarning.get();
    case HandPose::Stun:
        return t.handStun.get();
    }
    return t.handRest.get();
}

void Rendering::drawHand(SDL_Renderer *renderer, const Texture &t, const Hand &hand)
{
    if (hand.shown > 0)
    {
        SDL_FRect dst = hand.handRect();
        SDL_FRect src = {0.0f, 0.0f, dst.w, dst.h};
        SDL_FlipMode flip = hand.flipped ? SDL_FLIP_HORIZONTAL : SDL_FLIP_NONE;
        SDL_RenderTextureRotated(renderer, handPose(t, hand.pose), &src, &dst, 0, nullptr, flip);
    }
}

void Rendering::drawCircles(SDL_Renderer *renderer, const Texture &t, const Game &game)
{
    if (game.phase != Phase::BossFight || game.activateAttack == -1)
    {
        return; // no attack happens
    }
    const Stage &st = STAGES[game.plan[game.activateAttack].stage];
    float approach = st.appoarchBeat * game.beatTime; // seconds a circle is on screen before its beat
    drawTrail(renderer, t, game, approach);
    // Last circle first, so the next one to click ends up on top
    for (int i = game.circleCount - 1; i >= 0; i--)
    {
        const HitCircle &c = game.circles[i];
        // Stop here
        if (c.performance != Performance::None)
        {
            continue; // already hit or missed
        }
        float ahead = c.time - game.fightTime; // seconds until its beat
        if (ahead > approach || ahead < -BAD_WINDOW)
        {
            continue; // too early to show, or too late to hit
        }

        // 0 when it first appears, 1 once it has faded in
        // Note: std::clamp instead of SDL_clamp.
        // SDL_clamp is a C macro: it pastes its arguments in up to three times, so
        // SDL_clamp(count++, 0, 10) adds 2, and SDL_clamp(roll(), 0, 100) can call roll() three times.
        // std::clamp is a real function: each argument is worked out once, and all three must
        // be the same type (0.0f, 1.0f for a float), so mixing types is a compile error, not a bug.
        // Speed is the same: in a release build both compile to identical machine code.
        float fade = std::clamp((approach - ahead) / (approach * CIRCLE_FADE_IN), 0.0f, 1.0f);
        // 3 when it first appears, exactly 1 on the beat
        float ring = 1.0f + (RING_START - 1.0f) * std::clamp(ahead / approach, 0.0f, 1.0f);

        // The circle
        SDL_Texture *circle = t.circle[i].get();
        SDL_FRect dst = {c.x - CIRCLE_SIZE / 2.0f, c.y - CIRCLE_SIZE / 2.0f, CIRCLE_SIZE, CIRCLE_SIZE};
        SDL_SetTextureAlphaMod(circle, static_cast<Uint8>(255.0f * fade * CIRCLE_ALPHA));
        SDL_RenderTexture(renderer, circle, nullptr, &dst);
        SDL_SetTextureAlphaMod(circle, 255);

        // Its ring: the white picture, tinted to this circle's colour
        float ringSize = CIRCLE_SIZE * ring;
        SDL_FRect ringDst = {c.x - ringSize / 2.0f, c.y - ringSize / 2.0f, ringSize, ringSize};
        const SDL_Color &colour = CIRCLE_COLOURS[i];
        SDL_SetTextureColorMod(t.approach.get(), colour.r, colour.g, colour.b);
        SDL_SetTextureAlphaMod(t.approach.get(), static_cast<Uint8>(255.0f * fade));
        SDL_RenderTexture(renderer, t.approach.get(), nullptr, &ringDst);
    }
    // Put the ring back to plain white and solid for next time
    SDL_SetTextureColorMod(t.approach.get(), 255, 255, 255);
    SDL_SetTextureAlphaMod(t.approach.get(), 255);
}

void Rendering::drawTrail(SDL_Renderer *renderer, const Texture &t, const Game &game, float approach)
{
    for (int i = 0; i + 1 < game.circleCount; i++)
    {
        const HitCircle &from = game.circles[i];
        const HitCircle &to = game.circles[i + 1];
        if (!circleShowing(from, approach, game.fightTime) || !circleShowing(to, approach, game.phaseTime))
        {
            continue; // the trail only joins two circles that are both on screen
        }

        // The line from one centre to the other
        float dx = to.x - from.x;
        float dy = to.y - from.y;
        float length = std::sqrt(dx * dx + dy * dy);
        if (length < 2.0f * CIRCLE_R)
        {
            continue; // the circles touch: no room for dots between them
        }

        // Fade in as the next circle appears
        float appeared = game.fightTime - (to.time - approach); // seconds since `to` appeared
        float fade = std::clamp(appeared / (approach * TRAIL_FADE_IN), 0.0f, 1.0f);
        SDL_SetTextureAlphaMod(t.trailDot.get(), static_cast<Uint8>(255.0f * fade));

        // A dot every TRAIL_GAP pixels, from the edge of one circle to the edge of the next
        for (float d = CIRCLE_R + 6.0f; d < length - CIRCLE_R - 4.0f; d += TRAIL_GAP)
        {
            float x = from.x + dx * (d / length);
            float y = from.y + dy * (d / length);
            SDL_FRect dot = {x - TRAIL_DOT_SIZE / 2.0f, y - TRAIL_DOT_SIZE / 2.0f, TRAIL_DOT_SIZE, TRAIL_DOT_SIZE};
            SDL_RenderTexture(renderer, t.trailDot.get(), nullptr, &dot);
        }
    }
    SDL_SetTextureAlphaMod(t.trailDot.get(), 255);
}

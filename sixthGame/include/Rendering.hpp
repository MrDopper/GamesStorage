#pragma once

#include <SDL3/SDL.h>
#include "Hole.hpp"
#include "Texture.hpp"
#include "Game.hpp"
#include "Boss.hpp"
#include "ScreenCrack.hpp"
#include <string>

// Fill a rectange with a colour
namespace Rendering
{
    constexpr float HOLE_W = 200.0f; // Giving pixels
    constexpr float HOLE_H = 100.0f;
    constexpr float FLASH_TIME = 0.1f; //// How long it flashes red.
    constexpr SDL_Color FLASH_TINT = {255, 120, 120, 255};

    constexpr float STAR_SIZE = 96.0f;
    constexpr float STAR_GROWTH = 0.5f; // how much bigger it grows
    constexpr float STAR_Y = -40.0f;    // its center, from the hole's top

    constexpr float MALLET_SIZE = 128.0f;
    constexpr SDL_FPoint MALLET_HEAD = {44.0f, 44.0f}; // Estimate pixel image
    const SDL_FPoint MALLET_PIVOT = {110.5f, 110.5f};
    constexpr double SWING_ANGLE = -35.0; // degrees of tilt at the hint

    constexpr float STRIP_H = 70.0f; // The strip across the top of the window, and the end of the round
    constexpr float TITLE_X = 12.0f;
    constexpr float TITLE_Y = 2.0f;
    constexpr float TITLE_SCALE = 0.4;
    constexpr float BAR_INSET = 4.0f;

    // ——————————————————The hit of circle—————————————————//

    constexpr float CIRCLE_SIZE = 112.0f * CIRCLE_R / 48.0f;
    constexpr float CIRCLE_ALPHA = 0.85f;
    constexpr float CIRCLE_FADE_IN = 0.3f; // fade in over the first 30% of the approach
    constexpr float RING_START = 3.0f;     // The ring starts 3x from the circle
    constexpr SDL_Color CIRCLE_COLOURS[MAX_CIRCLE] = {{255, 107, 107, 255}, {79, 195, 247, 255}, {155, 225, 93, 255}, {179, 136, 255, 255}, {255, 200, 61, 255}, {46, 230, 201, 255}, {255, 143, 216, 255}, {255, 159, 67, 255}};

    // ——————————————————The hit trail—————————————————//
    constexpr float TRAIL_DOT_SIZE = 16.0f; // trail_dot.png is 16 x 16
    constexpr float TRAIL_GAP = 16.0f;      // pixels from one dot to the next
    constexpr float TRAIL_FADE_IN = 0.4f;   // fade in over the first 40% of the next circle's approach
    // ———————————————————————————————————————————————————//
    const SDL_Color STRIP_COLOUR = {20, 50, 20, 110};    // SEE-through green
    const SDL_Color FRAME_COLOUR = {255, 255, 255, 255}; // white
    const SDL_Color BAR_COLOUR = {155, 255, 93, 255};    // bright green
    const SDL_Color LOW_HEALTH = {255, 0, 0, 255};       // Low on health
    const SDL_Color DIM_COLOUR = {0, 0, 0, 120};
    const SDL_Color KING_BAR_COLOUR = {229, 59, 44, 255}; // red: the King's health
    constexpr float KING_BAR_X = 260.0f;                  // just right of the title
    constexpr float KING_BAR_W = 170.0f;         // see-through black
    void drawRect(SDL_Renderer *renderer, const SDL_FRect &rect, const SDL_Color &colour);
    void drawHole(SDL_Renderer *renderer, const Texture &t, const Hole &hole);                 // Draw one hole: its back, then its mole, then its front lip
    void drawBar(SDL_Renderer *renderer, SDL_FRect frame, float fraction, SDL_Color colour); // a framed bar, filled to fraction (0 to 1)
    void drawhub(SDL_Renderer *renderer, const Texture &t, const Game &game, float viewWidth); // The strip across the top: the tile on the left, and timer bar
    void drawMallet(SDL_Renderer *renderer, const Texture &t, float mouseX, float mouseY, float swingTimer);
    void drawTimesUp(SDL_Renderer *renderer, const Texture &t, float viewWidth, float viewHeight); // Dim the whole field, and show the "Time's up!" banner in the middle
    void drawStar(SDL_Renderer *renderer, const Texture &t, const Hole &hole);                     // Draw a hole's star, growing and fading as its timer runs down
    void drawCrackScreen(SDL_Renderer *renderer, const Texture &t, const ScreenCrack &crack, float viewWidth, float viewHeight);
    void drawFrame(SDL_Renderer *renderer, const Texture &t, const Game &game, float mouseX, float mouseY, float viewWidth, float viewHeight);
    void updateTitle(SDL_Window *window, const Game &game); // Show the score in the title bar, and how to play again once time's up
    void drawBoss(SDL_Renderer *renderer, const Texture &t, const Boss &boss);
    void drawHand(SDL_Renderer *renderer, const Texture &t, const Hand &hand);
    void drawCircles(SDL_Renderer *renderer, const Texture &t, const Game &game);
    void drawTrail(SDL_Renderer *renderer, const Texture &t, const Game &game, float approach);
}
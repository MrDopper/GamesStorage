
/* Name: Whack-a-Mole
Project description: Have you ever get furious because your garden is infested with moles?
This game will help you relief your stress by whacking a mole.
Created by: Jackson Vi
Version: V.0.0.1
Libraries: SDL3, SDL3_Image
*/
#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>
#include <SDL3_image/SDL_image.h>
#include <string>

const int WINDOW_W = 800;
const int WINDOW_H = 600;
const float MAX_DELTA = 0.1f; // The longest frame we'll allow, in seconds

// The holes: three rows of three
const int HOLE_COLS = 3;
const int HOLE_ROWS = 3;
const int HOLE_COUNT = HOLE_COLS * HOLE_ROWS;
const float HOLE_W = 200.0f; // Giving pixels
const float HOLE_H = 100.0f;
// Set up the position for the first hole
const float FIRST_HOLE_X = 70.0f;
const float FIRST_HOLE_Y = 176.0f;
const float HOLE_GAP_X = 230.0f;
const float HOLE_GAP_Y = 160.0f;

// The moles, and the round
const float MOLE_W = 120.0f;        // mole.png is 120 to 140
const float MOLE_OFFSET_X = 40.0f;  // the mole's left edge, from the hole's
const float MOLE_BASE_Y = 70.0f;    // Its bottom edge, hidden by the lip
const float MOLE_MAX_SHOW = 130.0f; // pixels showing when it's fully up
const float RISE_SPEED = 520.0f;    // pixels per second. going up and down
const float ROUND_TIME = 60.0f;     // second in a round
const float START_UP_TIME = 1.2f;   // how long a mole waits, at the start
const float END_UP_TIME = 0.55;     // and by the end of the round
const float START_SPAWN_GAP = 0.9f; // seconds between moles, at the start
const float END_SPAWN_GAP = 0.45f;  // and by the end
const int SPAWN_TRIES = 10;         // random holes to try for a new mole

// Bonking, and the timers that a click starts
const float BONK_TIME = 0.4f;  // how long a bonked mole stays dazed.
const float FLASH_TIME = 0.1f; // How long it flashes red.
const SDL_Color FLASH_TINT = {255, 120, 120, 255};
const float SWING_TIME = 0.15f; // seconds for the mallet to swing back.
const float STAR_TIME = 0.4f;   // seconds for a star to fade away.

// The mallet, and the star that burst out of a bonked mole
const float MALLET_SIZE = 128.0f;

const SDL_FPoint MALLET_HEAD = {44.0f, 44.0f}; // Estimate pixel image
const SDL_FPoint MALLET_PIVOT = {110.5f, 110.5f};
const double SWING_ANGLE = -35.0; // degrees of tilt at the hint
const float STAR_SIZE = 96.0f;
const float STAR_GROWTH = 0.5f; // how much bigger it grows
const float STAR_Y = -40.0f;    // its center, from the hole's top

// The strip across the top of the window, and the end of the round
const float STRIP_H = 70.0f;
const float TITLE_X = 12.0f; // where the title goes in the strip
const float TITLE_Y = 2.0f;
const float TITLE_SCALE = 0.4f;
const SDL_FRect TIMER_BAR = {470.0f, 24.0f, 300.0f, 22.0f};
const float BAR_INSET = 4.0f; // the gap inside the bar's frame

const SDL_Color STRIP_COLOUR = {20, 50, 20, 110};    // SEE-through green
const SDL_Color FRAME_COLOUR = {255, 255, 255, 255}; // white
const SDL_Color BAR_COLOUR = {155, 255, 93, 255};    // bright green
const SDL_Color DIM_COLOUR = {0, 0, 0, 120};         // see-through black

// The five things a mole can be doing
enum class MoleState
{
    Hidden,
    Rising,
    Up,
    Bonked,
    Sinking
};
// ONe hole, and the mole that lives in it
struct Hole
{
    float x; // The hole's top-left corner on screen
    float y;
    MoleState state;
    float shown;      // How many pixels of the mole are showing
    float timer;      // Seconds left while it's Up or Boned
    float startTimer; // second left on this hole's star
    float facingLeft; // true to draw the mole flipped
};
// Every picture in the game, each one starting as "not loaded yet"
struct Textures
{
    SDL_Texture *grass = nullptr;
    SDL_Texture *holeBack = nullptr;
    SDL_Texture *holdFront = nullptr;
    SDL_Texture *mole = nullptr;
    SDL_Texture *moleBonked = nullptr;
    SDL_Texture *mallet = nullptr;
    SDL_Texture *star = nullptr;
    SDL_Texture *title = nullptr;
    SDL_Texture *timesUp = nullptr;
};

// Everything that changes while you play
struct Game
{
    Hole holes[HOLE_COUNT];
    int score;
    float timeLeft;
    float spawnTimer; // seconds until the next mole comes up
    float swingTimer; // seconds left in the mallet's swing
    bool gameOver;
};

SDL_Texture *loadTexture(SDL_Renderer *renderer, const char *path)
{
    SDL_Texture *texture = IMG_LoadTexture(renderer, path);
    if (texture == nullptr)
        SDL_Log("Couldn't load %s: %s", path, SDL_GetError());
    return texture;
}

// Load every picture, and report whether they all loaded
bool loadTextures(SDL_Renderer *renderer, Textures &t)
{
    t.grass = loadTexture(renderer, "assets/grass.png");
    t.holeBack = loadTexture(renderer, "assets/hole_back.png");
    t.holdFront = loadTexture(renderer, "assets/hole_front.png");
    t.mole = loadTexture(renderer, "assets/mole.png");
    t.moleBonked = loadTexture(renderer, "assets/moleBonked.png");
    t.mallet = loadTexture(renderer, "assets/mallet.png");
    t.star = loadTexture(renderer, "assets/star.png");
    t.title = loadTexture(renderer, "assets/title.png");
    t.timesUp = loadTexture(renderer, "assets/timesUp.png");
    return t.grass && t.holdFront && t.holeBack && t.mole && t.mallet && t.moleBonked && t.star && t.title && t.timesUp;
}
void destroyTexture(SDL_Texture *&texture)
{
    if (texture != nullptr)
    {
        SDL_DestroyTexture(texture);
        texture = nullptr;
    }
}
// Destroy every picture: safe even if some of them never loaded
void destroyTextures(Textures &t)
{
    destroyTexture(t.grass);
    destroyTexture(t.holeBack);
    destroyTexture(t.holdFront);
    destroyTexture(t.mole);
    destroyTexture(t.moleBonked);
    destroyTexture(t.mallet);
    destroyTexture(t.star);
    destroyTexture(t.star);
    destroyTexture(t.title);
    destroyTexture(t.timesUp);
}

// Put everything hol in its place, send every mole down, and reset
void resetGame(Game &game)
{
    for (int i = 0; i < HOLE_COUNT; i++)
    {
        Hole &hole = game.holes[i];
        int col = i % HOLE_COLS;
        int row = i / HOLE_COLS;
        hole.x = FIRST_HOLE_X + col * HOLE_GAP_X;
        hole.y = FIRST_HOLE_Y + row * HOLE_GAP_Y;
        hole.state = MoleState::Hidden;
        hole.shown = 0.0f;
        hole.timer = 0.0f;
        hole.startTimer = 0.0f;
        hole.facingLeft = false;
    }
    game.score = 0;
    game.timeLeft = ROUND_TIME;
    game.spawnTimer = START_SPAWN_GAP;
    game.swingTimer = 0.0f;
    game.gameOver = false;
}

// A number partway from a to b: a when t is 0, and b when t is 1
/*lerp is short for linear interpolation, finds the number
that's a fraction t on the way from a to b. When t is 0, the answer is a,
and when it's 1, the answer is b.
In between, b - a is the whole distance, t times that is the part
of it we've convered, and adding a starts up from the right place.

precondition: Halfway through the round
lerp(1.2f, 0.55f, 0.5f) is 0.875, so the mole waits for 0.875 seconds
*/
float lerp(float a, float b, float t)
{
    return a + (b - a) * t;
}

// send a mole up out of a random empty hole, if one turns up quickly
void spawnMole(Game &game)
{
    for (int attempt = 0; attempt < SPAWN_TRIES; attempt++)
    {
        Hole &hole = game.holes[SDL_rand(HOLE_COUNT)];
        if (hole.state == MoleState::Hidden)
        {
            hole.state = MoleState::Rising;
            hole.facingLeft = (SDL_rand(2) == 0);
            return;
        }
    }
}

// Move one mole through its life: up, a wait (or a bonk), and down again
void updateHole(Hole &hole, float delta, float upTime)
{
    switch (hole.state)
    {
    case MoleState::Hidden:
        break;

    case MoleState::Rising:
        hole.shown += RISE_SPEED * delta;
        if (hole.shown >= MOLE_MAX_SHOW)
        {
            hole.shown = MOLE_MAX_SHOW;
            hole.state = MoleState::Up;
            hole.timer = upTime;
        }
        break;
    case MoleState::Up:
    case MoleState::Bonked:
        hole.timer -= delta;
        if (hole.timer <= 0.0f)
            hole.state = MoleState::Sinking;
        break;

    case MoleState::Sinking:
        hole.shown -= RISE_SPEED * delta;
        if (hole.shown <= 0.0f)
        {
            hole.shown = 0.0f;
            hole.state = MoleState::Hidden;
        }
        break;
    }
    if (hole.startTimer > 0.0f)
    {
        hole.startTimer -= delta;
    }
}

// Move the whole game on by one frame
void updateGame(Game &game, float delta)
{
    if (game.swingTimer > 0.0f)
    {
        game.swingTimer -= delta;
    }
    // How far through the round we are: 0 at the start, and 1 at the end
    float progress = 1.0f - game.timeLeft / ROUND_TIME;
    float upTime = lerp(START_UP_TIME, END_UP_TIME, progress);

    for (int i = 0; i < HOLE_COUNT; i++)
    {
        updateHole(game.holes[i], delta, upTime);
    }
    if (game.gameOver)
    {
        return; // The moles finish what they're doing, but no more come
    }
    game.timeLeft -= delta;
    if (game.timeLeft <= 0.0f)
    {
        game.timeLeft = 0.0f;
        game.gameOver = true;
        return;
    }
    game.spawnTimer -= delta;
    if (game.spawnTimer <= 0.0f)
    {
        spawnMole(game);
        game.spawnTimer = lerp(START_SPAWN_GAP, END_SPAWN_GAP, progress);
    }
}

// Where the showing part of a hole's mole is, on screen
SDL_FRect moleRect(const Hole &hole)
{
    SDL_FRect rect;
    rect.x = hole.x + MOLE_OFFSET_X;
    rect.y = hole.y + MOLE_BASE_Y - hole.shown;
    rect.w = MOLE_W;
    rect.h = hole.shown;
    return rect;
}

// Bonk the mole under the mallet, if there is one, and report a hit
bool whack(Game &game, float mouseX, float mouseY)
{
    SDL_FPoint point = {mouseX, mouseY};
    for (int i = 0; i < HOLE_COUNT; i++)
    {
        Hole &hole = game.holes[i];
        bool hittable = hole.state == MoleState::Rising || hole.state == MoleState::Up;
        SDL_FRect rect = moleRect(hole);
        if (hittable && SDL_PointInRectFloat(&point, &rect))
        {
            hole.state = MoleState::Bonked;
            hole.timer = BONK_TIME;
            hole.startTimer = STAR_TIME;
            game.score++;
            return true;
        }
    }
    return false;
}

// Show the score in the title bar, and how to play again once time's up
void updateTitle(SDL_Window *window, const Game &game)
{
    std::string title = "Whack-a-Mole   Score: " + std::to_string(game.score);
    if (game.gameOver)
    {
        title += "   (Press R to play again)";
    }
    SDL_SetWindowTitle(window, title.c_str());
}

// Draw a hole's star, growing and fading as its timer runs down
void drawStar(SDL_Renderer *renderer, const Textures &t, const Hole &hole)
{
    if (hole.startTimer <= 0.0f)
    {
        return;
    }
    float life = hole.startTimer / STAR_TIME; // 1 when it's new, 0 at the end
    float size = STAR_SIZE * (1.0f + STAR_GROWTH * (1.0f - life));
    float centerX = hole.x + HOLE_W / 2.0f;
    float centerY = hole.y + STAR_Y;
    SDL_FRect dst = {centerX - size / 2.0f, centerY - size / 2.0f, size, size};

    SDL_SetTextureAlphaMod(t.star, static_cast<Uint8>(255.0f * life));
    SDL_RenderTexture(renderer, t.star, nullptr, &dst);
    SDL_SetTextureAlphaMod(t.star, 255); // solid again, for next time
}
void drawMallet(SDL_Renderer *renderer, const Textures &t, float mouseX, float mouseY, float swingTimer)
{
    SDL_FRect dst = {mouseX - MALLET_HEAD.x, mouseY - MALLET_HEAD.y, MALLET_SIZE, MALLET_SIZE};

    double angle = 0.0;
    if (swingTimer > 0.0f)
    {
        angle = SWING_ANGLE * (swingTimer / SWING_TIME);
    }
    SDL_RenderTextureRotated(renderer, t.mallet, nullptr, &dst, angle, &MALLET_PIVOT, SDL_FLIP_NONE);
}

// Fill a rectange with a colour
void drawRect(SDL_Renderer *renderer, const SDL_FRect &rect, const SDL_Color &colour)
{
    SDL_SetRenderDrawColor(renderer, colour.r, colour.g, colour.b, colour.a);
    SDL_RenderFillRect(renderer, &rect);
}
// The strip across the top: the tile on the left, and timer bar
void drawHub(SDL_Renderer *renderer, const Textures &t, const Game &game)
{
    SDL_FRect strip = {0.0f, 0.0f, static_cast<float>(WINDOW_W), STRIP_H};
    drawRect(renderer, strip, STRIP_COLOUR);

    float titleW = 0.0f;
    float titleH = 0.0f;
    SDL_GetTextureSize(t.title, &titleW, &titleH);
    SDL_FRect titleRect = {TITLE_X, TITLE_Y, titleW * TITLE_SCALE, titleH * TITLE_SCALE};
    SDL_RenderTexture(renderer, t.title, nullptr, &titleRect);
    SDL_SetRenderDrawColor(renderer, FRAME_COLOUR.r, FRAME_COLOUR.g, FRAME_COLOUR.b, FRAME_COLOUR.a);
    SDL_RenderRect(renderer, &TIMER_BAR);

    float fraction = game.timeLeft / ROUND_TIME; // 1 when full, 0 when empty
    SDL_FRect fill = {TIMER_BAR.x + BAR_INSET, TIMER_BAR.y + BAR_INSET, (TIMER_BAR.w - 2.0f * BAR_INSET) * fraction, TIMER_BAR.h - 2.0f * BAR_INSET};
    drawRect(renderer, fill, BAR_COLOUR);
}

// Dim the whole field, and show the "Time's up!" banner in the middle
void drawTimesUp(SDL_Renderer *renderer, const Textures &t)
{
    SDL_FRect everything = {0.0f, 0.0f, static_cast<float>(WINDOW_W), static_cast<float>(WINDOW_H)};
    drawRect(renderer, everything, DIM_COLOUR);

    float w = 0.0f;
    float h = 0.0f;
    SDL_GetTextureSize(t.timesUp, &w, &h);
    SDL_FRect dst = {(WINDOW_W - w) / 2.0f, (WINDOW_H - h) / 2.0f, w, h};
    SDL_RenderTexture(renderer, t.timesUp, nullptr, &dst);
}
// Draw one hole: its back, then its mole, then its front lip
void drawHole(SDL_Renderer *renderer, const Textures &t, const Hole &hole)
{
    SDL_FRect holeRect = {hole.x, hole.y, HOLE_W, HOLE_H};
    SDL_RenderTexture(renderer, t.holeBack, nullptr, &holeRect);
    if (hole.shown > 0.0f)
    {
        // Just the top of the mole: the part that's out of the mole
        SDL_FRect src = {0.0f, 0.0f, MOLE_W, hole.shown};
        SDL_FRect dst = moleRect(hole);

        bool bonked = hole.state == MoleState::Bonked;
        SDL_Texture *picture = bonked ? t.moleBonked : t.mole;
        SDL_FlipMode flip = hole.facingLeft ? SDL_FLIP_HORIZONTAL : SDL_FLIP_NONE;
        // A quick red flash, just after a hit
        bool flashing = bonked && hole.timer > BONK_TIME - FLASH_TIME;
        if (flashing)
        {
            SDL_SetTextureColorMod(picture, FLASH_TINT.r, FLASH_TINT.g, FLASH_TINT.b);
        }
        SDL_RenderTextureRotated(renderer, picture, &src, &dst, 0.0, nullptr, flip);
        if (flashing)
        {
            SDL_SetTextureColorMod(picture, 255, 255, 255); // Back to normal
        }
    }
    SDL_RenderTexture(renderer, t.holdFront, nullptr, &holeRect);
}

int main(int argc, char *argv[])
{
    if (!SDL_Init(SDL_INIT_VIDEO))
    {
        SDL_Log("Cannot initialize SDL: %s", SDL_GetError());
        return 1;
    }
    SDL_Window *window = SDL_CreateWindow("Whack a Mole", WINDOW_W, WINDOW_H, 0);
    if (!window)
    {
        SDL_Log("Cannot create window: %s", SDL_GetError());
        SDL_Quit();
        return 1;
    }
    SDL_Renderer *renderer = SDL_CreateRenderer(window, nullptr);
    if (!renderer)
    {
        SDL_Log("SDL_Renderer failed: %s", SDL_GetError());
        SDL_DestroyWindow(window);
        SDL_Quit();
        return 1;
    }
    // Show each frame in step with the monitor's refresh
    SDL_SetRenderVSync(renderer, 1);

    // Let see-through colours belnd with whatever is behind them
    SDL_SetRenderDrawBlendMode(renderer, SDL_BLENDMODE_BLEND);

    // The window's incon is a surface: a picture in ordinary memory
    SDL_Surface *icon = IMG_Load("assets/icon.png");
    if (icon != nullptr)
    {
        SDL_SetWindowIcon(window, icon);
        SDL_DestroySurface(icon); // The window keeps its own copy
    }

    // Load every pciture, or tidy up and stop if any of them is missing
    Textures textures;
    if (!loadTextures(renderer, textures))
    {
        destroyTextures(textures); // The ones that did load
        SDL_DestroyRenderer(renderer);
        SDL_DestroyWindow(window);
        SDL_Quit();
        return 1;
    }
    // The whole game, in its starting state
    Game game{}; // creates the gam with every member set to zero
    resetGame(game);
    updateTitle(window, game);
    SDL_HideCursor();
    Uint64 lastTime = SDL_GetTicks();
    bool running = true;
    SDL_Event event;
    while (running)
    {
        while (SDL_PollEvent(&event))
        {
            if (event.type == SDL_EVENT_QUIT)
            {
                running = false;
            }
            if (event.type == SDL_EVENT_KEY_DOWN && !event.key.repeat)
            {
                if (event.key.key == SDLK_ESCAPE)
                {
                    running = false;
                }
                else if (event.key.key == SDLK_R && game.gameOver)
                {
                    resetGame(game);
                    updateTitle(window, game);
                }
            }
            if (event.type == SDL_EVENT_MOUSE_BUTTON_DOWN && event.button.button == SDL_BUTTON_LEFT)
            {
                game.swingTimer = SWING_TIME;
                if (!game.gameOver && whack(game, event.button.x, event.button.y))
                {
                    updateTitle(window, game);
                }
            }
        }

        Uint64 now = SDL_GetTicks();
        float delta = (now - lastTime) / 1000.0f;
        lastTime = now;
        // Precondition: if detla time is greater than tenth of second
        if (delta > MAX_DELTA)
        {
            // Capped it.
            delta = MAX_DELTA;
        }
        // MOve the game on by one frame
        bool wasOver = game.gameOver;
        updateGame(game, delta);
        if (game.gameOver != wasOver)
        {
            updateTitle(window, game); // the round has just ended
        }
        // Draw the frame, starting with the grass.
        // This function draws texture over and over.
        // first nullptr means drawing all of it. second nullptr means drawing the whole window.
        SDL_RenderTextureTiled(renderer, textures.grass, nullptr, 1.0f, nullptr);
        for (int i = 0; i < HOLE_COUNT; i++)
            drawHole(renderer, textures, game.holes[i]);
        for (int i = 0; i < HOLE_COUNT; i++)
        {
            drawStar(renderer, textures, game.holes[i]);
        }
        drawHub(renderer, textures, game);
        if (game.gameOver)
        {
            drawTimesUp(renderer, textures);
        }
        float mouseX = 0.0f;
        float mouseY = 0.0f;
        SDL_GetMouseState(&mouseX, &mouseY);
        drawMallet(renderer, textures, mouseX, mouseY, game.swingTimer);
        SDL_RenderPresent(renderer);
    }
    SDL_DestroyWindow(window);
    SDL_DestroyRenderer(renderer);
    SDL_Quit();
    return 0;
}

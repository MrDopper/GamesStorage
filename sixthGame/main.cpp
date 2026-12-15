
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
#include "Rendering.hpp"
#include "MusicPlayer.hpp"
#include "Game.hpp"
#include "Hole.hpp"
#include "Texture.hpp"
#include <string>

const int WINDOW_W = 800;
const int WINDOW_H = 600;
const float MAX_DELTA = 0.1f;   // The longest frame we'll allow, in seconds
const int SWAP_TIME_MS = 42699; // After 42 seconds, the audio will switch to different one.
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
    Texture textures;
    if (!loadTextures(renderer, textures))
    {
        destroyTextures(textures); // The ones that did load
        SDL_DestroyRenderer(renderer);
        SDL_DestroyWindow(window);
        SDL_Quit();
        return 1;
    }
    /*
    MusicPlayer music;
    MusicPlayer background;
    if (!music.load("assets/music/themeSong.mp3") || !music.play())
    {
        SDL_Log("Cannot start music: %s", SDL_GetError());

        music.close();
        destroyTextures(textures);
        SDL_DestroyRenderer(renderer);
        SDL_DestroyWindow(window);
        SDL_Quit();
        return 1;
    }
    if (!background.load("assets/music/screenCrack.mp3"))
    {
        SDL_Log("Cannot start music: %s", SDL_GetError());

        music.close();
        destroyTextures(textures);
        SDL_DestroyRenderer(renderer);
        SDL_DestroyWindow(window);
        SDL_Quit();
        return 1;
    }
    */
    // The whole game, in its starting state
    Game game{}; // creates the gam with every member set to zero
    game.reset();
    updateTitle(window, game);
    SDL_HideCursor();
    Uint64 lastTime = SDL_GetTicks();
    bool running = true;
    SDL_Event event;
    bool swapped = false;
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
                    game.reset();
                    updateTitle(window, game);
                }
            }
            if (event.type == SDL_EVENT_MOUSE_BUTTON_DOWN && event.button.button == SDL_BUTTON_LEFT)
            {
                game.whack(event.button.x, event.button.y);
                updateTitle(window, game); // Both hits and misses can change the score.
            }
        }
        if (!running)
        {
            break;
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
        /*
        if (!swapped && music.positionMs() >= SWAP_TIME_MS)
        {
            music.pause();
            background.play();
            swapped = true;
        }
        if (swapped == true && !background.isPlaying())
        {
            music.resume();
        }

        */

        game.updateGame(delta);

        if (game.gameOver != wasOver)
        {
            updateTitle(window, game); // the round has just ended
        }
        // Read the drawing dimensions for this frame.
        int outputWidth = 0;
        int outputHeight = 0;

        if (!SDL_GetCurrentRenderOutputSize(
                renderer, &outputWidth, &outputHeight))
        {
            SDL_Log("Cannot get drawing size: %s", SDL_GetError());
            break;
        }

        const float viewWidth = static_cast<float>(outputWidth);
        const float viewHeight = static_cast<float>(outputHeight);
        float mouseX = 0.0f;
        float mouseY = 0.0f;
        SDL_GetMouseState(&mouseX, &mouseY);
        Rendering::drawFrame(renderer, textures, game, mouseX, mouseY, viewWidth, viewHeight);
        SDL_RenderPresent(renderer);
    }
    // background.close();
    // music.close();
    destroyTextures(textures);
    SDL_DestroyWindow(window);
    SDL_DestroyRenderer(renderer);
    SDL_Quit();
    return 0;
}

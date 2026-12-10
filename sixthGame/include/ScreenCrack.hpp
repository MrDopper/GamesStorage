#include "SDL3/SDL.h"
#include<cmath>
// The cracked-glass effect: hidden until the King attacks
class ScreenCrack
{
public:
    void strike()
    {
        level_ = 1.0f;
        target_ = FAINT;
        flash_.start(FLASH_TIME);
    } // attack: flash + full crack
    void clear() { target_ = 0.0f; } // attack over: fade away

    void update(float delta)
    {
        flash_.tick(delta);
        level_ = std::max(target_, level_ - FADE_SPEED * delta); // fades down to target_
    }

    void draw(SDL_Renderer *renderer, SDL_Texture *crack, const SDL_FRect &screen) const
    {
        if (level_ > 0.0f)
            draw::tinted(renderer, crack, nullptr, screen, {255, 255, 255, Uint8(255 * level_)});
        if (flash_.running())
            draw::fillRect(renderer, screen, {255, 255, 255, Uint8(150 * flash_.fractionLeft())});
    }

private:
    static constexpr float FAINT = 0.3f;      // how visible it stays during an attack
    static constexpr float FADE_SPEED = 1.5f; // per second
    static constexpr float FLASH_TIME = 0.25f;
    float level_ = 0.0f;
    float target_ = 0.0f;
    Countdown flash_;
};
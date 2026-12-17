#include "ScreenCrack.hpp"

void ScreenCrack::flash(float second)
{
    flashTime = second;
    flashLength = second;
}
void ScreenCrack::addCrack()
{
    if (crack >= NUMBER_OF_CRACK)
    {
        return;
    } 
    if (crack == 0)
    {
        leftCrack = 1.0f;
    }
    else
    {
        rightCrack = 1.0f;
    }
    crack++;
}
void ScreenCrack::reset()
{
    *this = ScreenCrack{}; // This object sets to default
}

void ScreenCrack::update(float delta)
{
    // The flash counts down, and stops at zero
    flashTime = std::max(0.0f, flashTime - delta);

    // The left crack fades down to faint, but only once it exists
    if (crack > 0)
    {
        leftCrack = std::max(FAINT, leftCrack - FADE_SPEED * delta);
    }
}
// How strong the white flash is: 1 is full strength, 0 is over
float ScreenCrack::flashAlpha() const
{
    if (flashLength <= 0.0f)
    {
        return 0.0f;
    }
    return flashTime / flashLength;
}

#include "beatTracker.hpp"
#include <algorithm>
#include <cmath>

namespace
{
    constexpr float TEMPO_CENTRE = 120.0f; // between 60 bpm and 180 bpm
    constexpr float TEMPO_SPREAD = 1.0f;   // Between octave (From C1 to C2 is one octave)
    constexpr float REFINE_RANGE = 1.5f;   // Reduce the spike of rough tempo
    constexpr float REFINE_STEP = 0.01f;
    constexpr float ROUND_WHOLE_NUMBER = 0.08f; // Round it
    constexpr float FIRST_HIT = 0.5f;           // In music, song often don't start with a first actually note but a rest beat.

}

BeatTracker::BeatTracker(float minBpm, float maxBpm) : minBpm(minBpm), maxBpm(maxBpm) {}

/**
 * Analyze the amplitude of the signal at discrete instant
 */
BeatInfo BeatTracker::analyse(const std::vector<float> &samples, int sampleRate) const
{
    OnSet onset = strength(samples, sampleRate);
    BeatInfo info;
    /*If the song is too short (less than 1 min)
    PBM stays 0

    */
    if (onset.values.size() < 2 * static_cast<size_t>(60.0f / minBpm / onset.hopSeconds))
    {
        return info; // Under 2 beats, return 0 bpm
    }
    info.bpm = refineBpm(onset, roughBpm(onset));
    info.firstBeatMs = firstBeatMs(onset, info.bpm);
    return info;
}
/**
 * The function turns sound into a curve that spikes at every drum kick.
 * It measures loudness every 4ms
 * the sum of squared samples,in decibels.
 */
OnSet BeatTracker::strength(const std::vector<float> &samples, int sampleRate) const
{
    // lround is a function to round float number
    const int hop = static_cast<int>(sampleRate * TARGET_HOP_SECONDS);
    std::vector<float> loudness;
    for (size_t start = 0; start + hop <= samples.size(); start += hop)
    {
        double energy = 0.0;
        for (int i = 0; i < hop; i++)
        {
            energy += samples[start + i] * samples[start + i];
        }
        loudness.push_back(10.0f * std::log10(static_cast<float>(energy) + 1e-10f));
    }
    OnSet onset;
    onset.hopSeconds = static_cast<float>(hop) / sampleRate;
    onset.values.assign(loudness.size(), 0.0f); // Replace all the value with 0
    for (size_t i = 1; i < loudness.size(); i++)
    {
        onset.values[i] = std::max(0.0f, loudness[i] - loudness[i - 1]); // Store all spike every hop that we measure from above.
    }
    return onset;
}

float BeatTracker::roughBpm(const OnSet &onset) const
{
    return 0.0f;
}

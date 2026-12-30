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
    const int hop = static_cast<int>(std::lround(sampleRate * TARGET_HOP_SECONDS));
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
    const std::vector<float> &value = onset.values;
    const float hop = onset.hopSeconds;
    const int shortBurst = static_cast<int>((60.0f / maxBpm) / hop);
    const int longBurst = static_cast<int>((60.0f / minBpm) / hop) + 1;
    const int n = static_cast<int>(value.size());

    float mean = 0.0f;
    for (float x : value)
    {
        mean += x;
    }
    mean = mean / std::max(1, n);
    std::vector<float> match(longBurst + 2, 0.0f);
    /**
     * A lag is ashift, counted om onset steps
     * A shift of one beat's is the same thing as a tempo
     */
    for (int lag = shortBurst - 1; lag <= longBurst + 1 && lag < n; lag++)
    {
        double sum = 0.0;
        for (int i = 0; i + lag < n; i++)
        {
            sum += (value[i] - mean) * (value[i + lag] - mean); // The slope
        }
        match[lag] = static_cast<float>(sum / (n - lag));
    }
    int best = shortBurst;
    float bestScore = -1e30f;
    for (int lag = shortBurst; lag <= longBurst && lag < n; lag++)
    {
        float bpm = 60.0f / (lag * hop);
        float octaves = std::log2(bpm / TEMPO_CENTRE);
        /**
         * Bell curve: (Will explain more later)
         */
        float weight = std::exp(-0.5f * (octaves / TEMPO_SPREAD) * (octaves / TEMPO_SPREAD));
        if (match[lag] * weight > bestScore)
        {
            bestScore = match[lag] * weight;
            best = lag;
        }
    }
    // Get the curve between two lags
    float a = match[best - 1], b = match[best], c = match[best + 1];
    /**
     * The shift is the peak between two lags
     * Use parabola to calculate curve
     * y = ax^2 + by + c
     */
    float shift = (a - 2.0f * b + c) != 0.0f ? 0.5f * (a - c) / (a - 2.0f * b + c) : 0.0f;
    return 60.0f / ((best + std::clamp(shift, -0.5f, 0.5f)) * hop);
}

float BeatTracker::refineBpm(const OnSet &onset, float rough) const
{
    float bestBpm = rough;
    float bestScore = -1.0f;
    for (float bpm = rough - REFINE_RANGE; bpm <= rough + REFINE_RANGE; bpm += REFINE_STEP)
    {
        const float beat = 60.0f / bpm;
        for (float start = 0.0f; start < beat; start += onset.hopSeconds)
        {
            float score = gridScore(onset, beat, start);
            if (score > bestScore)
            {
                bestScore = score;
                bestBpm = bpm;
            }
        }
    }
    float whole = std::round(bestBpm);
    return std::abs(bestBpm - whole) <= ROUND_WHOLE_NUMBER ? whole : bestBpm;
}

float BeatTracker::firstBeatMs(const OnSet &onset, float bpm) const
{
    const float beat = 60.0f / bpm;
    const float end = onset.values.size() * onset.hopSeconds;

    /**
     * Where the beat grid lines up with the spike best
     */
    float bestStart = 0.0f, bestScore = -1.0f;
    for (float start = 0.0f; start < beat; start += 0.001f)
    {
        float score = gridScore(onset, beat, start);
        if (score > bestScore)
        {
            bestScore = score;
            bestStart = start;
        }
    }
    std::vector<float> hits;
    for (float t = bestStart; t < end; t += beat)
    {
        float strongest = 0.0f;
        for (float d = -2 * onset.hopSeconds; d <= 2 * onset.hopSeconds; d += onset.hopSeconds)
        {
            strongest = std::max(strongest, onsetAt(onset, t + d)); // a hit can l
        }
        hits.push_back(strongest);
    }
    if (hits.empty())
    {
        return bestStart * 1000.0f;
    }
    std::vector<float> sorted = hits;
    std::nth_element(sorted.begin(), sorted.begin() + sorted.size() / 2, sorted.end());
    const float typical = sorted[sorted.size() / 2];
    for (size_t k = 0; k < hits.size(); k++)
    {
        if (hits[k] >= FIRST_HIT * typical)
        {
            return (bestStart + k * beat) * 1000.0f;
        }
    }
    return bestStart * 1000.0f;
}

float BeatTracker::onsetAt(const OnSet &onset, float seconds)
{
    float pos = seconds / onset.hopSeconds;
    int i = static_cast<int>(pos);
    if (i < 0 || i + 1 >= static_cast<int>(onset.values.size()))
    {
        return 0.0f;
    }
    float t = pos - i;
    return onset.values[i] * (1.0f - t) + onset.values[i + 1] * t;
}

float BeatTracker::gridScore(const OnSet &onset, float beatSeconds, float startSeconds)
{
    const float end = onset.values.size() * onset.hopSeconds;
    float score = 0.0f;
    for (float t = startSeconds; t < end; t += beatSeconds)
    {
        score += onsetAt(onset, t);
    }
    return score;
}

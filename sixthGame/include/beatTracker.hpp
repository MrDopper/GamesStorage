#pragma once
#include <vector>

/// @brief Caputure suddent changes at the beginning of transient regions
struct OnSet
{
    std::vector<float> values;
    float hopSeconds = 0.0f;
};

/// @brief this struct will store song's purse
struct BeatInfo
{
    float bpm = 0.0f;         // beat per minutes
    float firstBeatMs = 0.0f; // Get the first purse of the song
};

/// @brief
class BeatTracker
{
public:
    /// @brief This return the tempo of select song
    /// @param minBpm the slowest the beat can get
    /// @param maxBpm the fastest the beat can get
    BeatTracker(float minBpm = 60.0f, float maxBpm = 180.0f);
    BeatInfo analyse(const std::vector<float> &samples, int sampleRate) const;
    /// @brief Return a highest note of the strong for every second.
    /// @param smaples
    /// @param sampleRate
    /// @return
    OnSet strength(const std::vector<float> &samples, int sampleRate) const;
    /// @brief the beat spacing where the beat spacing fits
    /// @param onset the sequence between the first detectable movement of the vocal and the stable vibration of the vocal folds.
    /// @param rough
    /// @return (Estimate bpm of the song)
    float roughBpm(const OnSet &onset) const;
    /// @brief A beat grid over the whole song, at each tempo
    /// @param onset
    /// @param rough
    /// @return  (Exact bpm of a song)
    float refineBpm(const OnSet &onset, float rough) const;
    /// @brief Find the first beat is
    /// @param onset
    /// @param bpm
    /// @return 
    float firstBeatMs(const OnSet &onset, float bpm) const;
    // Read Ellis's paper
    static constexpr float TARGET_HOP_SECONDS = 0.004f; // oneset value every 4ms
private:
    float minBpm;
    float maxBpm;

    // The onset at a time in seconds
    static float onsetAt(const OnSet &onset, float seconds);
    // Beat grid lines up with the spikes
    static float gridScore(const OnSet &onset, float beatSeconds, float startSeconds);
};
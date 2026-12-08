#pragma once

#include <chrono>
#include <memory>
#include <string>

struct MIX_Mixer;
struct MIX_Audio;
struct MIX_Track;

// Use this object from the main thread. close() must precede SDL_Quit().
class MusicPlayer
{
public:
    using Time = std::chrono::milliseconds;

    MusicPlayer();
    ~MusicPlayer();

    // Audio ownership and library initialization must not be copied.
    MusicPlayer(const MusicPlayer &) = delete;
    MusicPlayer &operator=(const MusicPlayer &) = delete;

    bool load(const std::string &path);

    // Start/restart at the beginning and play through the end of the song.
    bool play();

    // Play [start, end), measured from the beginning of the song.
    // For example, playSection(45s, 70s) plays a 25-second section.
    bool playSection(Time start, Time end);

    bool pause();
    bool resume();
    bool stop();
    bool isPlaying() const;

    // On success, fills position with the reported input position in the song.
    // This is the mixer's position, not a measurement of speaker latency.
    // A paused/stopped track retains its last reported position.
    bool getPosition(Time &position) const;

    // Safe to call more than once. The destructor also calls this.
    void close() noexcept;

private:
    struct MixerDestroy
    {
        void operator()(MIX_Mixer *mixer) const noexcept;
    };

    struct AudioDestroy
    {
        void operator()(MIX_Audio *audio) const noexcept;
    };

    using MixerPtr = std::unique_ptr<MIX_Mixer, MixerDestroy>;
    using AudioPtr = std::unique_ptr<MIX_Audio, AudioDestroy>;

    bool initialize();
    bool requireLoadedTrack() const;

    bool mixerInitialized_ = false;
    MixerPtr mixer_{};
    AudioPtr audio_{};

    // Borrowed: the mixer owns its tracks and destroys them on shutdown.
    MIX_Track *track_ = nullptr;
};

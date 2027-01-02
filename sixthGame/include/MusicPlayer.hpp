#pragma once
#include <SDL3_mixer/SDL_mixer.h>
#include <string>
#include <cstdlib>
#include <memory>
#include <vector>
#include "beatTracker.hpp"

static constexpr int ANALYSE_RATE = 11025; // 44100 hz / 4
static constexpr int BUFFER_SIZE = 4096; //Or whatever works best
struct MixerDestroy
{
    void operator()(MIX_Mixer *mixer) const noexcept
    {
        MIX_DestroyMixer(mixer);
    }
};
struct TrackDestroy
{
    void operator()(MIX_Track *track) const noexcept
    {
        MIX_DestroyTrack(track);
    }
};
struct AudioDestroyer
{
    void operator()(MIX_Audio *audio) const noexcept
    {
        MIX_DestroyAudio(audio);
    }
};

using mixerPtr = std::unique_ptr<MIX_Mixer, MixerDestroy>;
using trackPtr = std::unique_ptr<MIX_Track, TrackDestroy>;
using audioPtr = std::unique_ptr<MIX_Audio, AudioDestroyer>;

// One song: its sound, plus what the game needs to play along with it
struct Song
{
    std::string name;
    audioPtr audio; // the decoded song
    float bpm = 0.0f;
    float firstBeatMs = 0.0f;                                                       // where the first beat is, from the start of the file
    float beatMs() const { return 60000.0f / bpm; }                                 // one beat, in ms
    float barStartMs(int bar) const { return firstBeatMs + bar * 4.0f * beatMs(); } // where bar number `bar` starts
};

class MusicPlayer
{
public:
    MusicPlayer() = default;
    ~MusicPlayer();
    MusicPlayer(const MusicPlayer &) = delete;            // MusicPlayer a = b;
    MusicPlayer &operator=(const MusicPlayer &) = delete; // a = b;
    // Load a song and add it to the list. Returns its number, or -1 if it failed
    int addSong(const std::string &name, const std::string &path, bool findBeats = true);
    int find(const std::string &name) const; // a song's number by name, or -1
    static std::vector<float> decodeSong(const std::string &path, int sampleRate);

    bool play(int song); // start this song from the beginning
    // bool load(const std::string &path);
    bool pause();
    bool resume();
    void close(); // give everything back now (before SDL_Quit)
    bool isPlaying() const;

    // Own SDL objects, so copying would destroy objects twice which result crash. Therefore, prevent copy
    int64_t positionMs() const;           // Tracking position of beat per frame
    int64_t songDuration(int song) const; // How long the song is
    const Song *current() const;          // The current of the song is playing at the momment

private:
    bool intialize();
    bool intialized = false;

    mixerPtr mixer;
    std::vector<Song> songs;
    trackPtr track;
    int playing = -1; // No song is playing.
};

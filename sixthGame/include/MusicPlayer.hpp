#pragma once
#include <SDL3_mixer/SDL_mixer.h>
#include <string>
#include <cstdlib>

class MusicPlayer
{
public:
    MusicPlayer() = default;
    ~MusicPlayer();
    bool load(const std::string &path);
    void close();
    bool play();
    bool resume();
    bool isPlaying() const;
    bool pause();
    // Own SDL objects, so copying would destroy objects twice which result crash. Therefore, prevent copy
    MusicPlayer(const MusicPlayer &) = delete;            // MusicPlayer a = b;
    MusicPlayer &operator=(const MusicPlayer &) = delete; // a = b;
    int64_t positionMs() const;                           // Tracking position of beat per frame
    int32_t swapTime(const float tempo, float atTime);
    float calculateSongTempo();
private:
    bool initialize();
    MIX_Audio *audio = nullptr;
    MIX_Mixer *mixer = nullptr;
    MIX_Track *track = nullptr;
    const u_int32_t BEATPERMINUTE= 60000; //in miliseconds
    const u_int8_t BAR = 4;
};
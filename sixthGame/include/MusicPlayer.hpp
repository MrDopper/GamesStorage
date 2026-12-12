#pragma once
#include <SDL3_mixer/SDL_mixer.h>
#include <string>

class MusicPlayer
{
public:
    MusicPlayer() = default;
    ~MusicPlayer();
    bool load(const std::string &path);
    void close();
    bool play();
    // Own SDL objects, so copying would destroy objects twice which result crash. Therefore, prevent copy
    MusicPlayer(const MusicPlayer &) = delete;            // MusicPlayer a = b;
    MusicPlayer &operator=(const MusicPlayer &) = delete; // a = b;

private:
    bool initialize();
    MIX_Audio *audio = nullptr;
    MIX_Mixer *mixer = nullptr;
    MIX_Track *track = nullptr;
};
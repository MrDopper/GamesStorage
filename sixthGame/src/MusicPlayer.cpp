#include "MusicPlayer.hpp"

MusicPlayer::~MusicPlayer()
{
    close();
}

int64_t MusicPlayer::positionMs() const
{
    int64_t frame = MIX_GetTrackPlaybackPosition(track); // Store

    return MIX_TrackFramesToMS(track, frame);
}

int32_t MusicPlayer::swapTime(const float tempo, float atTime)
{
    float beat = BEATPERMINUTE / tempo;
    float beat_per_bar = beat * BAR;
    float numBar = atTime / beat_per_bar;
    return 32 + numBar * beat_per_bar;
}
bool MusicPlayer::initialize()
{
    if (!MIX_Init())
    {
        SDL_Log("Cannot initialize SDL_Mixer: %s", SDL_GetError());
        return false;
    }
    mixer = MIX_CreateMixerDevice(SDL_AUDIO_DEVICE_DEFAULT_PLAYBACK, nullptr);
    if (mixer == nullptr)
    {
        SDL_Log("Cannot intialize MIX_Mixer: %s", SDL_GetError());
        MIX_Quit();
        return false;
    }
    track = MIX_CreateTrack(mixer);
    if (track == nullptr)
    {
        SDL_Log("Cannot find MIX_Track: %s", SDL_GetError());
        MIX_DestroyMixer(mixer);
        mixer = nullptr;
        MIX_Quit();
        return false;
    }
    return true;
}
bool MusicPlayer::load(const std::string &path)
{
    // No path is given
    if (path.empty())
    {
        return false;
    }
    if (mixer == nullptr)
    {
        if (!initialize())
        {
            return false;
        }
    }
    MIX_Audio *newAudio = MIX_LoadAudio(mixer, path.c_str(), true);
    if (newAudio == nullptr)
    {
        SDL_Log("Audio failed: %s, Cannot load song: %s", path.c_str(), SDL_GetError());
        return false;
    }
    // Checking if the new audio is inside track player
    if (!MIX_SetTrackAudio(track, newAudio))
    {
        MIX_DestroyAudio(newAudio);
        SDL_Log("Cannot set the audio to track: %s", SDL_GetError());
        return false;
    }
    // Check if there is any old song current playing
    if (audio != nullptr && audio != newAudio)
    {
        MIX_DestroyAudio(audio);
        audio = nullptr;
    }
    // If there is no song, load it
    audio = newAudio;
    return true;
}
bool MusicPlayer::play()
{
    if (audio == nullptr)
    {
        SDL_Log("There is no song available: %s", SDL_GetError());
        return false;
    }

    return MIX_PlayTrack(track, 0);
}
bool MusicPlayer::resume()
{
    return MIX_ResumeTrack(track);
}
bool MusicPlayer::isPlaying() const
{
    return MIX_TrackPlaying(track);
}
bool MusicPlayer::pause()
{
    return MIX_PauseTrack(track);
}
void MusicPlayer::close()
{
    if (mixer != nullptr)
    {
        if (track != nullptr)
        {
            MIX_DestroyTrack(track);
            track = nullptr;
        }
        if (audio != nullptr)
        {
            MIX_DestroyAudio(audio);
            audio = nullptr;
        }
        MIX_DestroyMixer(mixer);
        mixer = nullptr;
        MIX_Quit();
    }
}
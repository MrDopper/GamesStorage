#include "MusicPlayer.hpp"

MusicPlayer::~MusicPlayer()
{
    close();
}

int MusicPlayer::addSong(const std::string &name, const std::string &path, bool findBeats)
{
    if (!mixer && !intialize())
    {
        return -1;
    }
    audioPtr audio(MIX_LoadAudio(mixer.get(), path.c_str(), true));
    if (!audio)
    {
        SDL_Log("Cannot load %s: %s", path.c_str(), SDL_GetError());
        return -1;
    }
    BeatInfo beats;
    if (findBeats)
    {
        beats = BeatTracker().analyse(decodeSong(path, ANALYSE_RATE), ANALYSE_RATE);
        if (beats.bpm <= 0.0f)
        {
            SDL_Log("No Beat found in %s", path.c_str());
        }
        else
        {
            SDL_Log("%s: %.2f BPM, first beat at %.0f ms", name.c_str(), beats.bpm, beats.firstBeatMs);
        }
    }
    songs.push_back(Song{name, std::move(audio), beats.bpm, beats.firstBeatMs});
    return static_cast<int>(songs.size()) - 1; // its number: where it sits in the list
}

int MusicPlayer::find(const std::string &name) const
{
    for (int i = 0; i < static_cast<int>(songs.size()); i++)
    {
        if (songs[i].name == name)
        {
            return i;
        }
    }
    return -1;
}

void MusicPlayer::close()
{
    track.reset();
    songs.clear();
    mixer.reset();
    playing = -1;
    if (intialized)
    {
        MIX_Quit();
        intialized = false;
    }
}

int64_t MusicPlayer::positionMs() const
{
    Sint64 frame = MIX_GetTrackPlaybackPosition(track.get()); // Store

    return MIX_TrackFramesToMS(track.get(), frame);
}

int64_t MusicPlayer::songDuration(int song) const
{
    if (song < 0 || song >= static_cast<int>(songs.size()))
    {
        return -1;
    }
    MIX_Audio *audio = songs[song].audio.get();
    Sint64 frames = MIX_GetAudioDuration(audio);
    if (frames < 0)
    {
        return -1; // SDL can't tell: MIX_DURATION_UNKNOWN or MIX_DURATION_INFINITE
    }
    return MIX_AudioFramesToMS(audio, frames);
}

const Song *MusicPlayer::current() const
{
    if (playing == -1)
    {
        return nullptr;
    }
    return &songs[playing];
}

bool MusicPlayer::intialize()
{
    if (!MIX_Init())
    {
        SDL_Log("Cannot initialize SDL_Mixer: %s", SDL_GetError());
        return false;
    }
    intialized = true;
    mixer.reset(MIX_CreateMixerDevice(SDL_AUDIO_DEVICE_DEFAULT_PLAYBACK, nullptr));
    if (!mixer)
    {
        SDL_Log("Cannot intialize MIX_Mixer: %s", SDL_GetError());
        close();
        return false;
    }
    track.reset(MIX_CreateTrack(mixer.get()));
    if (!track)
    {
        SDL_Log("Cannot find MIX_Track: %s", SDL_GetError());
        close();
        return false;
    }
    return true;
}
// ——————————————————————Actions—————————————————————————//
bool MusicPlayer::play(int song)
{
    if (song < 0 || song >= static_cast<int>(songs.size()))
    {
        SDL_Log("No song number %d", song);
        return false;
    }
    if (!MIX_SetTrackAudio(track.get(), songs[song].audio.get()))
    {
        SDL_Log("Cannot put %s on the track: %s", songs[song].name.c_str(), SDL_GetError());
        return false;
    }
    playing = song;
    return MIX_PlayTrack(track.get(), 0);
}
bool MusicPlayer::resume()
{
    return MIX_ResumeTrack(track.get());
}
bool MusicPlayer::isPlaying() const
{
    return MIX_TrackPlaying(track.get());
}

bool MusicPlayer::pause()
{
    return MIX_PauseTrack(track.get());
}

std::vector<float> MusicPlayer::decodeSong(const std::string &path, int sampleRate)
{
    std::vector<float> samples;
    MIX_AudioDecoder *decoder = MIX_CreateAudioDecoder(path.c_str(), 0);
    if (decoder == nullptr)
    {
        SDL_Log("cannot open %s: %s", path.c_str(), SDL_GetError());
        return samples;
    }
    float buffer[4096];
    int byte = 0;
    SDL_AudioSpec want = {SDL_AUDIO_F32, 1, sampleRate};
    while ((byte = MIX_DecodeAudio(decoder, buffer, sizeof(buffer), &want)) > 0)
    {
        samples.insert(samples.end(), buffer, buffer + byte / sizeof(float));
    }
    MIX_DestroyAudioDecoder(decoder);
    return samples;
}

#include "MusicPlayer.hpp"

#include <SDL3/SDL.h>
#include <SDL3_mixer/SDL_mixer.h>

#include <utility>

void MusicPlayer::MixerDestroy::operator()(MIX_Mixer *mixer) const noexcept
{
    MIX_DestroyMixer(mixer);
}

void MusicPlayer::AudioDestroy::operator()(MIX_Audio *audio) const noexcept
{
    MIX_DestroyAudio(audio);
}

MusicPlayer::MusicPlayer() = default;

MusicPlayer::~MusicPlayer()
{
    close();
}

bool MusicPlayer::initialize()
{
    if (mixer_ && track_ != nullptr)
    {
        return true;
    }

    if (!mixerInitialized_)
    {
        if (!MIX_Init())
        {
            return false;
        }

        mixerInitialized_ = true;
    }

    // This also acquires SDL's audio subsystem for this mixer.
    mixer_.reset(MIX_CreateMixerDevice(
        SDL_AUDIO_DEVICE_DEFAULT_PLAYBACK, nullptr));

    if (!mixer_)
    {
        close();
        return false;
    }

    track_ = MIX_CreateTrack(mixer_.get());

    if (track_ == nullptr)
    {
        close();
        return false;
    }

    return true;
}

bool MusicPlayer::load(const std::string &path)
{
    if (path.empty())
    {
        SDL_SetError("Music path must not be empty");
        return false;
    }

    if (!initialize())
    {
        return false;
    }

    // Predecode once at load time. This uses more RAM, but avoids decoding
    // the compressed song during playback and makes section playback useful.
    AudioPtr nextAudio{MIX_LoadAudio(mixer_.get(), path.c_str(), true)};

    if (!nextAudio)
    {
        return false;
    }

    if (!MIX_StopTrack(track_, 0))
    {
        return false;
    }

    if (!MIX_SetTrackAudio(track_, nextAudio.get()))
    {
        return false;
    }

    // The new song is attached successfully. Release our old song reference.
    audio_ = std::move(nextAudio);
    return true;
}

bool MusicPlayer::requireLoadedTrack() const
{
    if (track_ == nullptr || !audio_)
    {
        SDL_SetError("Load a song before controlling music playback");
        return false;
    }

    return true;
}

bool MusicPlayer::play()
{
    if (!requireLoadedTrack())
    {
        return false;
    }

    // Default options: start at zero, no loops, and no section end limit.
    // Call once to start, or call again deliberately to restart the song.
    return MIX_PlayTrack(track_, 0);
}

bool MusicPlayer::playSection(Time start, Time end)
{
    if (!requireLoadedTrack())
    {
        return false;
    }

    if (start < Time{0} || end <= start)
    {
        SDL_SetError("Music section requires 0 <= start < end");
        return false;
    }

    SDL_PropertiesID options = SDL_CreateProperties();

    if (options == 0)
    {
        return false;
    }

    bool configured = SDL_SetNumberProperty(
        options,
        MIX_PROP_PLAY_START_MILLISECOND_NUMBER,
        static_cast<Sint64>(start.count()));

    if (configured)
    {
        // MAX is an absolute position in the song, not end - start.
        configured = SDL_SetNumberProperty(
            options,
            MIX_PROP_PLAY_MAX_MILLISECONDS_NUMBER,
            static_cast<Sint64>(end.count()));
    }

    bool started = configured && MIX_PlayTrack(track_, options);

    // MIX_PlayTrack copies its options; the temporary properties can go now.
    SDL_DestroyProperties(options);
    return started;
}

bool MusicPlayer::pause()
{
    return requireLoadedTrack() && MIX_PauseTrack(track_);
}

bool MusicPlayer::resume()
{
    return requireLoadedTrack() && MIX_ResumeTrack(track_);
}

bool MusicPlayer::stop()
{
    // Stopping an empty player is already complete.
    return track_ == nullptr || MIX_StopTrack(track_, 0);
}

bool MusicPlayer::isPlaying() const
{
    return track_ != nullptr && MIX_TrackPlaying(track_);
}

bool MusicPlayer::getPosition(Time &position) const
{
    if (!requireLoadedTrack())
    {
        return false;
    }

    Sint64 frames = MIX_GetTrackPlaybackPosition(track_);

    if (frames < 0)
    {
        return false;
    }

    Sint64 milliseconds = MIX_TrackFramesToMS(track_, frames);

    if (milliseconds < 0)
    {
        return false;
    }

    position = Time{milliseconds};
    return true;
}

void MusicPlayer::close() noexcept
{
    // The mixer destroys its borrowed track and closes its audio device.
    track_ = nullptr;
    mixer_.reset();
    audio_.reset();

    if (mixerInitialized_)
    {
        MIX_Quit();
        mixerInitialized_ = false;
    }
}
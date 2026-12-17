#include "baertgame/pch.hpp"
#include "audio.hpp"

#include "audio_renderer.hpp"
#include "baertgame/dev/engine_loggers.hpp"

#include <SDL3/SDL.h>
#include <string>
#include <utility>

namespace baert
{

Audio::Audio(AudioRenderer *renderer, MIX_Audio *audio) : renderer(renderer), audio(audio)
{
}

std::expected<Audio, AudioError> Audio::Create(AudioRenderer &renderer, const std::filesystem::path &path)
{
    MIX_Mixer *mixer = renderer.GetMixer();
    const std::string path_str = path.string();

    if (!mixer)
    {
        LOG_WARNING(assets_logger, "Failed to load audio {}: mixer is null", path_str);
        return std::unexpected(AudioError::LoadFailed);
    }

    MIX_Audio *audio = MIX_LoadAudio(mixer, path_str.c_str(), false);
    if (!audio)
    {
        LOG_WARNING(assets_logger, "Failed to load audio {}: {}", path_str, SDL_GetError());
        return std::unexpected(AudioError::LoadFailed);
    }

    return Audio(&renderer, audio);
}

Audio::~Audio()
{
    Release();
}

Audio::Audio(Audio &&other) noexcept
    : renderer(std::exchange(other.renderer, nullptr)), audio(std::exchange(other.audio, nullptr))
{
}

Audio &Audio::operator=(Audio &&other) noexcept
{
    if (this != &other)
    {
        Release();

        renderer = std::exchange(other.renderer, nullptr);
        audio = std::exchange(other.audio, nullptr);
    }
    return *this;
}

std::expected<void, AudioError> Audio::Play(SoundInfo info)
{
    if (!renderer || !audio)
    {
        LOG_WARNING(audio_logger, "Cannot play invalid audio");
        return std::unexpected(AudioError::PlayFailed);
    }

    MIX_Track *track = renderer->FindFreeTrack();
    if (!track)
    {
        LOG_WARNING(audio_logger, "Failed to play audio: no free track");
        return std::unexpected(AudioError::NoFreeTrack);
    }

    if (!MIX_SetTrackAudio(track, audio))
    {
        LOG_WARNING(audio_logger, "Failed to set track audio: {}", SDL_GetError());
        return std::unexpected(AudioError::PlayFailed);
    }

    if (!MIX_SetTrackGain(track, info.volume))
    {
        LOG_WARNING(audio_logger, "Failed to set volume: {}", SDL_GetError());
    }

    const SDL_PropertiesID options = SDL_CreateProperties();
    if (!options)
    {
        LOG_WARNING(audio_logger, "Failed to create play options: {}", SDL_GetError());
    }
    else if (!SDL_SetNumberProperty(options, MIX_PROP_PLAY_LOOPS_NUMBER, info.loop ? int64{-1} : int64{0}))
    {
        LOG_WARNING(audio_logger, "Failed to set play options: {}", SDL_GetError());
    }

    const bool played = MIX_PlayTrack(track, options);
    if (!played)
    {
        LOG_WARNING(audio_logger, "Failed to play audio: {}", SDL_GetError());
        MIX_SetTrackAudio(track, nullptr);
    }

    if (options)
        SDL_DestroyProperties(options);

    if (!played)
        return std::unexpected(AudioError::PlayFailed);

    return {};
}

std::expected<void, AudioError> Audio::Pause()
{
    if (!renderer || !audio)
        return std::unexpected(AudioError::PauseFailed);

    bool ok = true;
    for (MIX_Track *track : renderer->tracks)
    {
        if (track && MIX_GetTrackAudio(track) == audio && MIX_TrackPlaying(track) && !MIX_TrackPaused(track))
        {
            if (!MIX_PauseTrack(track))
            {
                LOG_WARNING(audio_logger, "Failed to pause track: {}", SDL_GetError());
                ok = false;
            }
        }
    }

    if (!ok)
        return std::unexpected(AudioError::PauseFailed);

    return {};
}

std::expected<void, AudioError> Audio::Resume()
{
    if (!renderer || !audio)
        return std::unexpected(AudioError::ResumeFailed);

    bool ok = true;
    for (MIX_Track *track : renderer->tracks)
    {
        if (track && MIX_GetTrackAudio(track) == audio && MIX_TrackPaused(track))
        {
            if (!MIX_ResumeTrack(track))
            {
                LOG_WARNING(audio_logger, "Failed to resume track: {}", SDL_GetError());
                ok = false;
            }
        }
    }

    if (!ok)
        return std::unexpected(AudioError::ResumeFailed);

    return {};
}

std::expected<void, AudioError> Audio::Stop()
{
    if (!renderer || !audio)
        return std::unexpected(AudioError::StopFailed);

    bool ok = true;
    for (MIX_Track *track : renderer->tracks)
    {
        if (track && MIX_GetTrackAudio(track) == audio)
        {
            if ((MIX_TrackPlaying(track) || MIX_TrackPaused(track)) && !MIX_StopTrack(track, 0))
            {
                LOG_WARNING(audio_logger, "Failed to stop track: {}", SDL_GetError());
                ok = false;
            }
            MIX_SetTrackAudio(track, nullptr);
        }
    }

    if (!ok)
        return std::unexpected(AudioError::StopFailed);

    return {};
}

void Audio::Release()
{
    if (!audio)
        return;

    if (renderer)
        (void)Stop();

    MIX_DestroyAudio(audio);
    audio = nullptr;
    renderer = nullptr;
}

MIX_Audio *Audio::GetMixAudio() const
{
    return audio;
}

} // namespace baert

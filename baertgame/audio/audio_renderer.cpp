#include "baertgame/pch.hpp"
#include "audio_renderer.hpp"

#include "baertgame/dev/engine_loggers.hpp"
#include "baertgame/graphics/assets_manager.hpp"
#include "baertgame/utils/sdl/sdl_exception.hpp"

#include <SDL3/SDL.h>

namespace baert
{

std::expected<std::unique_ptr<AudioRenderer>, AudioError> AudioRenderer::Create()
{
    std::unique_ptr<AudioRenderer> audio_renderer(new AudioRenderer());
    audio_renderer->Init();
    return audio_renderer;
}

void AudioRenderer::Init()
{
    sdl_initialized = SDL_InitSubSystem(SDL_INIT_AUDIO);
    if (!sdl_initialized)
    {
        LOG_ERROR(audio_logger, "Failed to init SDL audio: {}", SDL_GetError());
        throw SdlException("Failed to init audio");
    }

    mix_initialized = MIX_Init();
    if (!mix_initialized)
    {
        LOG_ERROR(audio_logger, "Failed to init mixer: {}", SDL_GetError());
        throw SdlException("Failed to init mixer");
    }

    mixer = MIX_CreateMixerDevice(SDL_AUDIO_DEVICE_DEFAULT_PLAYBACK, nullptr);
    if (!mixer)
    {
        LOG_ERROR(audio_logger, "Failed to create mixer: {}", SDL_GetError());
        throw SdlException("Failed to create mixer");
    }

    for (MIX_Track *&track : tracks)
    {
        track = MIX_CreateTrack(mixer);
        if (!track)
        {
            LOG_WARNING(audio_logger, "Failed to create track: {}", SDL_GetError());
        }
    }
}

AudioRenderer::~AudioRenderer()
{
    // Destroying the mixer also destroys its tracks
    if (mixer)
        MIX_DestroyMixer(mixer);
    if (mix_initialized)
        MIX_Quit();
    if (sdl_initialized)
        SDL_QuitSubSystem(SDL_INIT_AUDIO);
}

std::expected<void, AudioError> AudioRenderer::Play(std::string_view name, SoundInfo info)
{
    auto audio = FindAudio(name);
    if (!audio)
        return std::unexpected(audio.error());

    return (*audio)->Play(info);
}

std::expected<void, AudioError> AudioRenderer::Pause(std::string_view name)
{
    auto audio = FindAudio(name);
    if (!audio)
        return std::unexpected(audio.error());

    return (*audio)->Pause();
}

std::expected<void, AudioError> AudioRenderer::Resume(std::string_view name)
{
    auto audio = FindAudio(name);
    if (!audio)
        return std::unexpected(audio.error());

    return (*audio)->Resume();
}

std::expected<void, AudioError> AudioRenderer::Stop(std::string_view name)
{
    auto audio = FindAudio(name);
    if (!audio)
        return std::unexpected(audio.error());

    return (*audio)->Stop();
}

void AudioRenderer::SetAssetManager(AssetManager *manager)
{
    assets = manager;
}

MIX_Mixer *AudioRenderer::GetMixer() const
{
    return mixer;
}

std::expected<Audio *, AudioError> AudioRenderer::FindAudio(std::string_view name) const
{
    auto sound = assets->GetSound(name);
    if (!sound)
        return std::unexpected(AudioError::SoundNotFound);

    return *sound;
}

MIX_Track *AudioRenderer::FindFreeTrack() const
{
    for (MIX_Track *track : tracks)
    {
        if (track && !MIX_TrackPlaying(track) && !MIX_TrackPaused(track))
            return track;
    }
    return nullptr;
}

} // namespace baert

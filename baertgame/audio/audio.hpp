#pragma once

#include "baertgame/common.hpp"

#include <SDL3_mixer/SDL_mixer.h>
#include <expected>
#include <filesystem>

namespace baert
{

class AudioRenderer;

enum class AudioError
{
    LoadFailed,
    SoundNotFound,
    NoFreeTrack,
    PlayFailed,
    PauseFailed,
    ResumeFailed,
    StopFailed,
};

struct SoundInfo
{
    bool loop = false;
    float volume = 1.0f;
};

class Audio
{
public:
    static std::expected<Audio, AudioError> Create(AudioRenderer &renderer, const std::filesystem::path &path);

    ~Audio();
    Audio(const Audio &) = delete;
    Audio &operator=(const Audio &) = delete;
    Audio(Audio &&other) noexcept;
    Audio &operator=(Audio &&other) noexcept;

    std::expected<void, AudioError> Play(SoundInfo info = {});
    std::expected<void, AudioError> Pause();
    std::expected<void, AudioError> Resume();
    std::expected<void, AudioError> Stop();

    [[nodiscard]] MIX_Audio *GetMixAudio() const;

private:
    Audio(AudioRenderer *renderer, MIX_Audio *audio);

    void Release();

    AudioRenderer *renderer = nullptr;
    MIX_Audio *audio = nullptr;
};

} // namespace baert

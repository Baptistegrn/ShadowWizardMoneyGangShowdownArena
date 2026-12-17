#pragma once

#include "baertgame/common.hpp"
#include "audio.hpp"

#include <SDL3_mixer/SDL_mixer.h>
#include <array>
#include <expected>
#include <memory>
#include <string_view>

namespace baert
{

class AssetManager;

class AudioRenderer
{
public:
    static std::expected<std::unique_ptr<AudioRenderer>, AudioError> Create();
    ~AudioRenderer();
    AudioRenderer(const AudioRenderer &) = delete;
    AudioRenderer &operator=(const AudioRenderer &) = delete;

    std::expected<void, AudioError> Play(std::string_view name, SoundInfo info = {});
    std::expected<void, AudioError> Pause(std::string_view name);
    std::expected<void, AudioError> Resume(std::string_view name);
    std::expected<void, AudioError> Stop(std::string_view name);

    void SetAssetManager(AssetManager *manager);
    MIX_Mixer *GetMixer() const;

private:
    friend class Audio;

    static constexpr uintsize MAX_TRACKS_USED = 100;

    AudioRenderer() = default;
    void Init();

    std::expected<Audio *, AudioError> FindAudio(std::string_view name) const;
    MIX_Track *FindFreeTrack() const;

    AssetManager *assets = nullptr;

    // for destroyer
    bool sdl_initialized = false;
    bool mix_initialized = false;

    MIX_Mixer *mixer = nullptr;
    std::array<MIX_Track *, MAX_TRACKS_USED> tracks{};
};

} // namespace baert

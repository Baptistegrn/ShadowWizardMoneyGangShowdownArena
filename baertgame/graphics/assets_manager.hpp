#pragma once

#include "baertgame/common.hpp"
#include "baertgame/audio/audio.hpp"
#include "texture.hpp"

#include <boost/unordered/unordered_flat_map.hpp>
#include <expected>
#include <filesystem>
#include <functional>
#include <string>
#include <string_view>

namespace baert
{
namespace fs = std::filesystem;

class Renderer;
class AudioRenderer;

enum class AssetError
{
    FolderNotFound,
    NotADirectory,
    IterationFailed,
    TextureNotFound,
    SoundNotFound
};

//with this struct we can find element in an hash with different string types
struct TransparentStringHash
{
    using is_transparent = void;

    uintsize operator()(std::string_view str) const noexcept
    {
        return std::hash<std::string_view>{}(str);
    }
};

class AssetManager
{
public:
    AssetManager(Renderer &renderer, AudioRenderer &audio_renderer);
    ~AssetManager() = default;

    AssetManager(const AssetManager &) = delete;
    AssetManager &operator=(const AssetManager &) = delete;

    // load all assets from folder and return assets count
    std::expected<int32, AssetError> LoadFolder(const fs::path &folder);

    std::expected<Texture *, AssetError> GetTexture(std::string_view name);
    std::expected<const Texture *, AssetError> GetTexture(std::string_view name) const;

    std::expected<Audio *, AssetError> GetSound(std::string_view name);
    std::expected<const Audio *, AssetError> GetSound(std::string_view name) const;

private:
    using TextureMap = boost::unordered_flat_map<std::string, Texture, TransparentStringHash, std::equal_to<>>;
    using SoundMap = boost::unordered_flat_map<std::string, Audio, TransparentStringHash, std::equal_to<>>;

    // todo : move function is
    static bool IsImage(const fs::path &path);
    static bool IsImage(const fs::directory_entry &entry);
    static bool IsSound(const fs::path &path);
    static bool IsSound(const fs::directory_entry &entry);

    Renderer &renderer;
    AudioRenderer &audio_renderer;
    TextureMap textures;
    SoundMap sounds;
};

} // namespace baert

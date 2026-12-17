#include "baertgame/pch.hpp"
#include "assets_manager.hpp"

#include "baertgame/dev/engine_loggers.hpp"
#include "renderer.hpp"

#include <cctype>
#include <system_error>
#include <utility>

namespace baert
{
namespace
{
// todo : move function
std::string ToLower(std::string_view str)
{
    std::string result(str);
    for (char &c : result)
    {
        c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
    }
    return result;
}
} // namespace

AssetManager::AssetManager(Renderer &renderer, AudioRenderer &audio_renderer)
    : renderer(renderer), audio_renderer(audio_renderer)
{
}

// todo : move function Is...
bool AssetManager::IsImage(const fs::path &path)
{
    const std::string ext = ToLower(path.extension().string());
    return ext == ".png" || ext == ".jpg" || ext == ".jpeg" || ext == ".bmp";
}

bool AssetManager::IsImage(const fs::directory_entry &entry)
{
    return IsImage(entry.path());
}

bool AssetManager::IsSound(const fs::path &path)
{
    const std::string ext = ToLower(path.extension().string());
    return ext == ".wav" || ext == ".ogg" || ext == ".mp3";
}

bool AssetManager::IsSound(const fs::directory_entry &entry)
{
    return IsSound(entry.path());
}

std::expected<int32, AssetError> AssetManager::LoadFolder(const fs::path &folder)
{
    std::error_code ec;
    if (!fs::exists(folder, ec))
    {
        LOG_WARNING(assets_logger, "Asset folder {} does not exist", folder.string());
        return std::unexpected(AssetError::FolderNotFound);
    }

    if (!fs::is_directory(folder, ec))
    {
        LOG_WARNING(assets_logger, "Asset path {} is not a directory", folder.string());
        return std::unexpected(AssetError::NotADirectory);
    }

    constexpr auto options = fs::directory_options::skip_permission_denied;

    fs::recursive_directory_iterator it(folder, options, ec);
    if (ec)
    {
        LOG_WARNING(assets_logger, "Failed to open asset folder {}: {}", folder.string(), ec.message());
        return std::unexpected(AssetError::IterationFailed);
    }

    int32 loaded_count = 0;

    for (const fs::recursive_directory_iterator end; it != end; it.increment(ec))
    {
        if (ec)
        {
            LOG_WARNING(assets_logger, "Error while scanning {}: {}", folder.string(), ec.message());
            ec.clear();
            continue;
        }

        const fs::directory_entry &entry = *it;
        if (!entry.is_regular_file(ec))
        {
            if (ec)
            {
                LOG_WARNING(assets_logger, "Failed to inspect {}: {}", entry.path().string(), ec.message());
                ec.clear();
            }
            continue;
        }

        if (IsImage(entry))
        {
            auto tex_result = Texture::Create(renderer, entry.path());
            if (!tex_result)
            {
                LOG_WARNING(assets_logger, "Failed to load texture {}", entry.path().string());
                continue;
            }

            std::string key = entry.path().stem().string();
            auto [map_it, inserted] = textures.insert_or_assign(std::move(key), std::move(*tex_result));
            if (!inserted)
            {
                LOG_WARNING(assets_logger, "Duplicate texture key {}, overwritten by {}", map_it->first,
                            entry.path().string());
            }

            ++loaded_count;
        }
        else if (IsSound(entry))
        {
            auto sound_result = Audio::Create(audio_renderer, entry.path());
            if (!sound_result)
            {
                LOG_WARNING(assets_logger, "Failed to load sound {}", entry.path().string());
                continue;
            }

            std::string key = entry.path().stem().string();
            auto [map_it, inserted] = sounds.insert_or_assign(std::move(key), std::move(*sound_result));
            if (!inserted)
            {
                LOG_WARNING(assets_logger, "Duplicate sound key {}, overwritten by {}", map_it->first,
                            entry.path().string());
            }

            ++loaded_count;
        }
    }

    return loaded_count;
}

std::expected<Texture *, AssetError> AssetManager::GetTexture(std::string_view name)
{
    auto it = textures.find(name);
    if (it == textures.end())
    {
        LOG_WARNING(assets_logger, "Texture {} not found in AssetManager", name);
        return std::unexpected(AssetError::TextureNotFound);
    }
    return &it->second;
}

std::expected<const Texture *, AssetError> AssetManager::GetTexture(std::string_view name) const
{
    auto it = textures.find(name);
    if (it == textures.end())
    {
        LOG_WARNING(assets_logger, "Texture {} not found in AssetManager", name);
        return std::unexpected(AssetError::TextureNotFound);
    }
    return &it->second;
}

std::expected<Audio *, AssetError> AssetManager::GetSound(std::string_view name)
{
    auto it = sounds.find(name);
    if (it == sounds.end())
    {
        LOG_WARNING(assets_logger, "Sound {} not found in AssetManager", name);
        return std::unexpected(AssetError::SoundNotFound);
    }
    return &it->second;
}

std::expected<const Audio *, AssetError> AssetManager::GetSound(std::string_view name) const
{
    auto it = sounds.find(name);
    if (it == sounds.end())
    {
        LOG_WARNING(assets_logger, "Sound {} not found in AssetManager", name);
        return std::unexpected(AssetError::SoundNotFound);
    }
    return &it->second;
}

} // namespace baert

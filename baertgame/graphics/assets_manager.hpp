#pragma once

#include "baertgame/common.hpp"
#include "texture.hpp"

#include <boost/unordered/unordered_flat_map.hpp>
#include <expected>
#include <filesystem>
#include <string>
#include <string_view>

namespace baert
{
namespace fs = std::filesystem;

class Renderer;

enum class AssetError
{
    FolderNotFound,
    NotADirectory,
    IterationFailed,
    TextureNotFound
};

class AssetManager
{
  public:
    explicit AssetManager(Renderer &renderer);
    ~AssetManager() = default;

    AssetManager(const AssetManager &) = delete;
    AssetManager &operator=(const AssetManager &) = delete;

    // load all assets from folder and return assets count
    std::expected<int32, AssetError> LoadFolder(const fs::path &folder);

    std::expected<Texture *, AssetError> GetTexture(std::string_view name);
    std::expected<const Texture *, AssetError> GetTexture(std::string_view name) const;

  private:
    // todo : move function is
    static bool IsImage(const fs::path &path);
    static bool IsImage(const fs::directory_entry &entry);
    static bool IsSound(const fs::path &path);
    static bool IsSound(const fs::directory_entry &entry);

    Renderer &renderer;
    boost::unordered_flat_map<std::string, Texture> textures;
};

} // namespace baert

#pragma once

#include <set>
#include <string>

namespace NativeMods {
// The game IO API accepts paths shorter than 260 bytes. Readers may run on worker threads.
enum class AssetMatch { None, PackageFirst, GameFirst };
#if defined(TES4_PTR64) && !defined(__SWITCH__)
bool HasAssetOverrides();
AssetMatch FindAsset(const char* logicalPath, char (&physicalPath)[260]);
std::string AssetKey(const char* logicalPath);
bool PreferModAssets();
// Consumed by the game thread after startup or after the F11 transaction.
bool HasChangedTextures();
std::set<std::string> TakeChangedTextures();
#else
inline bool HasAssetOverrides() { return false; }
inline AssetMatch FindAsset(const char*, char (&)[260]) { return AssetMatch::None; }
inline std::string AssetKey(const char*) { return {}; }
inline bool PreferModAssets() { return true; }
inline bool HasChangedTextures() { return false; }
inline std::set<std::string> TakeChangedTextures() { return {}; }
#endif
}

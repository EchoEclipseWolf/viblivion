#pragma once
#include <stdint.h>
#include <functional>

class TESForm;
class TESDataHandler;
namespace PluginAssetID
{
    void LoadOrder(TESDataHandler& data);
    uint32_t ForFilename(TESForm& form, const std::function<bool(uint32_t)>& exists);
    uint32_t ForTerrainTile(TESForm& world, int x, int y);
    uint32_t FromDistantLOD(uint32_t diskID);
}

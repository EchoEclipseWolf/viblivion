#include "TESShared/PluginAssetID.h"
#include "TESShared/PluginFormID.h"
#include "TESShared/TESDataHandler.h"
#include "TESShared/TESFile.h"
#include "TESShared/FileIO/FileFinder.h"
#include <array>
#include <fstream>
#include <string>
#include <shared_mutex>
#include <mutex>

namespace
{
    std::shared_mutex orderLock;
    std::array<uint32_t, 256> assetSlots;
}

void PluginAssetID::LoadOrder(TESDataHandler& data)
{
    std::array<uint32_t, 256> slots;
    slots.fill(PluginFormID::Invalid);
    const uint32_t activeCount = data.CountCompiled();
    // TES4LODGen writes absolute one-byte indices without plugin names. An optional
    // snapshot of its generation order lets the same assets follow a reordered plugin.
    std::ifstream order("Data/DistantLOD/LoadOrder.txt");
    if (order)
    {
        std::string line;
        size_t index = 0;
        while (index < slots.size() && std::getline(order, line))
        {
            if (line.compare(0, 3, "\xef\xbb\xbf") == 0) line.erase(0, 3);
            size_t first = line.find_first_not_of(" \t\r");
            if (first == std::string::npos || line[first] == '#') continue;
            line = line.substr(first, line.find_last_not_of(" \t\r") - first + 1);
            for (uint32_t i = 0; i < activeCount; ++i)
            {
                TESFile* file = data.GetCompiledFile(i);
                if (!_stricmp(file->GetFilename(), line.c_str()))
                {
                    slots[index] = file->GetCompileIndex();
                    break;
                }
            }
            ++index; // Missing plugins still occupy their original index.
        }
    }
    else
    {
        for (uint32_t i = 0; i < slots.size() && i < activeCount; ++i)
            slots[i] = data.GetCompiledFile(i)->GetCompileIndex();
    }
    std::unique_lock<std::shared_mutex> lock(orderLock);
    assetSlots = slots;
}

uint32_t PluginAssetID::FromDistantLOD(uint32_t diskID)
{
    std::shared_lock<std::shared_mutex> lock(orderLock);
    return PluginFormID::Find(assetSlots[diskID >> 24], diskID & PluginFormID::LocalMask);
}

uint32_t PluginAssetID::ForFilename(TESForm& form, const std::function<bool(uint32_t)>& exists)
{
    auto key = PluginFormID::Decode(form.GetFormID());
    uint32_t authored = key.local;
    if (TESFile* source = form.GetFile(0)) source->GetFileFormID(form.GetFormID(), authored);
    uint32_t generated = authored;
    {
        std::shared_lock<std::shared_mutex> lock(orderLock);
        for (uint32_t i = 0; i < assetSlots.size(); ++i)
            if (assetSlots[i] == key.slot) { generated = (i << 24) | key.local; break; }
    }
    if (generated != authored && exists(generated)) return generated;
    if (authored != key.local && exists(authored)) return authored;
    return key.local;
}

uint32_t PluginAssetID::ForTerrainTile(TESForm& world, int x, int y)
{
    return ForFilename(world, [&](uint32_t id) {
        char path[128];
        sprintf(path, ".\\Data\\Meshes\\Landscape\\LOD\\%i.%02i.%02i.32.NIF", static_cast<int>(id), x, y);
        return FileFinder::pFinder && FileFinder::pFinder->Exist(path, nullptr, 0, UINT32_MAX);
    });
}

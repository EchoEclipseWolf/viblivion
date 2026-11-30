// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/TESWeatherList.h).
#ifndef TESSHARED_TESWEATHERLIST_H
#define TESSHARED_TESWEATHERLIST_H

// One WLST entry.
// Type location src: FNV PDB.
// CLASS WeatherEntry. Name src: OR PDB
struct WeatherEntry
{
    TESWeather* pWeather;   // 00. Name src: OR PDB
    UInt32 uiChance;      // 04. Name src: OR PDB
};

// Weather types of a region with their chances (WLST subrecord).
// Type location src: OR PDB.
// CLASS TESWeatherList. Name src: OR PDB
class TESWeatherList : public BSSimpleList<void*>
{
public:
    // Enum src: OR PDB.
    // Type location src: OR PDB.
    enum WarningStatus
    {
        ENABLED = 0,
        DISABLED = 1,
        SKIP = 2,
    };
    // FUNCTION PC1.2.1 0x004EED50 XB1.2.1 ? PC1.2 0x004EED20 PC1.1 0x004E4980 PC1.0 0x004E4BD0 XB1.0 ?.
    TESWeatherList();
    // FUNCTION PC1.2.1 0x004EED70 XB1.2.1 ? PC1.2 0x004EED40 PC1.1 0x004E4860 PC1.0 0x004E4C10 XB1.0 ?.
    ~TESWeatherList();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004EEB30 XB1.2.1 0x822307A0 PC1.2 0x004EEB00 PC1.1 0x004E4740 PC1.0 0x004E4A40 XB1.0 ?.
    void Save(CHUNK_ID type);
    // Appends copies of the other list's entries, first deleting this list's unless keep is set.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004EED80 XB1.2.1 0x82230880 PC1.2 0x004EED50 PC1.1 0x004E49C0 PC1.0 0x004E4C40 XB1.0 ?.
    void CopyComponent(const TESWeatherList* other, bool keep);
    // Deletes every entry and frees the nodes.
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x005B1D70 XB1.2.1 0x82230AC8 PC1.2 0x005B1D20 PC1.1 0x004E4860 PC1.0 0x004E4C10 XB1.0 ?.
    void FlushList();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004EEB10 XB1.2.1 ? PC1.2 0x004EEAE0 PC1.1 0x004E4720 PC1.0 0x004E4950 XB1.0 ?.
    static SInt32 SortCompare(WeatherEntry* a, WeatherEntry* b);
    // Whether the entries differ from another list.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004EEBB0 XB1.2.1 ? PC1.2 0x004EEB80 PC1.1 0x004E47C0 PC1.0 0x004E4AC0 XB1.0 ?.
    bool CompareComponent(TESWeatherList* other);
    // Picks a weather from the list by chance.
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004EECE0 XB1.2.1 0x82230B20 PC1.2 0x004EECB0 PC1.1 0x004E4890 PC1.0 0x004E4B60 XB1.0 ?.
    TESWeather* GetRandomWeather();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004EEDD0 XB1.2.1 0x82230BF8 PC1.2 0x004EEDA0 PC1.1 0x004E4B10 PC1.0 0x004E4D90 XB1.0 ?.
    static void LoadWeatherListChunk(TESWeatherList* apWeatherList, TESFile* apFile, TESForm* pForm);
};

// Orders weather entries by descending chance.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004EEB10 XB1.2.1 ? PC1.2 0x004EEAE0 PC1.1 0x004E4720 PC1.0 0x004E4950 XB1.0 ?.
inline SInt32 TESWeatherList::SortCompare(WeatherEntry* p1, WeatherEntry* p2)
{
    if (p1->uiChance > p2->uiChance)
        return -1;
    return p1->uiChance < p2->uiChance;
}

#endif

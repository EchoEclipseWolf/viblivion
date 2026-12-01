// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/Settings/XGameSetting.h).
#ifndef TESSHARED_XGAMESETTING_H
#define TESSHARED_XGAMESETTING_H

#include "Gamebryo2.0/CORELIBS/NiMain/NiTStringMap.h"
#include "Oblivion/AI/PlayerCharacter.h"
#include "TESShared/FaceGen/BSFaceGenModel.h"
#include "TESShared/Settings/Setting.h"
#include "Types.h"

class TESFile;
template <class T0, class T1> class NiTMap;
template <class T0> class DFALL;
template <class T0> class NiTStringMap;
template <class T0> class SettingCollectionMap;

template <>
NiTMap<char const *, Setting * >::NiTMap(UInt32 hashSize);

// Type location src: inferred.
// CLASS BSTCaseInsensitiveStringMap. Name src: EXE
template <>
class BSTCaseInsensitiveStringMap<Setting * > : public NiTStringMap<Setting * >
{
public:
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    BSTCaseInsensitiveStringMap(UInt32 size) : NiTStringMap<Setting * >(size, false) {}
    // FUNCTION PC1.2.1 0x004A8090 XB1.2.1 ? PC1.2 0x004A7EB0 PC1.1 0x004A08B0 PC1.0 0x004A0A00 XB1.0 ?.
    virtual ~BSTCaseInsensitiveStringMap() {}
    virtual UInt32 KeyToHashIndex(const char* key) const;
};

// Type location src: inferred.
// CLASS SettingCollectionMap. Name src: EXE
template <class T>
class SettingCollectionMap : public SettingCollection<T >
{
public:
    SettingCollectionMap(UInt32 size);
    ~SettingCollectionMap();
    virtual void Add(T* setting);
    virtual void Remove(T* setting);
    virtual UInt32 GetViewerStrings(NiViewerStringsArray* strings);
    virtual bool WriteSettings();
    virtual bool ReadSettings();

    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool Get(const char* apName, T*& arpSetting) { return SettingsA.GetAt(apName, arpSetting); }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    T* GetPtr(const char* apName)
    {
        T* pSetting = 0;
        Get(apName, pSetting);
        return pSetting;
    }

    BSTCaseInsensitiveStringMap<T*> SettingsA;    // 10C. Name src: OR PDB
};

// Defined in XGameSetting.cpp.
template <> SettingCollectionMap<Setting>::SettingCollectionMap(UInt32 size);
template <> SettingCollectionMap<Setting>::~SettingCollectionMap();

// Type location src: OR PDB.
// CLASS GameSettingCollection. Name src: EXE
class GameSettingCollection : public SettingCollectionMap<Setting >
{
public:
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 0x004A0C10 PC1.0 0x004A0D60 XB1.0 ? GameSettingCollection::GameSettingCollection.
    GameSettingCollection(UInt32 auiHashSize = 0x191) : SettingCollectionMap<Setting >(auiHashSize) {}
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004A7FB0 XB1.2.1 0x821D7200 PC1.2 0x004A7DD0 PC1.1 0x004A08E0 PC1.0 0x004A0A30 XB1.0 ?.
    virtual UInt32 GetViewerStrings(NiViewerStringsArray* apStringsA);
    // Folded with other stubs returning false.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x006FE080 XB1.2.1 ? PC1.2 F0x00401230 PC1.1 F0x006D2060 PC1.0 F0x00401500 XB1.0 ?.
    virtual bool WriteSetting(Setting& arSetting) { return false; }
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004A7D60 XB1.2.1 0x821D72B8 PC1.2 0x004A7B80 PC1.1 0x004A0530 PC1.0 0x004A0690 XB1.0 ?.
    virtual bool ReadSetting(Setting& arSetting);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004A7CA0 XB1.2.1 ? PC1.2 0x004A7AC0 PC1.1 0x004A05F0 PC1.0 0x004A0750 XB1.0 ?.
    virtual bool Open(bool create);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004A7CB0 XB1.2.1 0x821D73A0 PC1.2 0x004A7AD0 PC1.1 0x004A0600 PC1.0 0x004A0760 XB1.0 ?.
    virtual bool Close();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004A8040 XB1.2.1 0x821D73B8 PC1.2 0x004A7E60 PC1.1 0x004A0970 PC1.0 0x004A0AC0 XB1.0 ?.
    virtual bool ReadSetting(TESFile* file, const char* name);
};

// FUNCTION PC1.2.1 0x004055E0 XB1.2.1 0x8211AF30 PC1.2 0x004055A0 PC1.1 0x004083F0 PC1.0 0x00408520 XB1.0 ?.
template <>
CPP_INLINE SettingT<GameSettingCollection>::~SettingT()
{
    Setting* pSetting = this;
    if (pSetting && pSetting->Key())
        SettingT<GameSettingCollection>::stCollection.SettingsA.RemoveAt(pSetting->pKey);
}

#endif

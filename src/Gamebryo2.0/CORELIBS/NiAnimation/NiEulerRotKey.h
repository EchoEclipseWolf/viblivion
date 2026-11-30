// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiAnimation/NiEulerRotKey.h).
#ifndef GAMEBRYO_NIEULERROTKEY_H
#define GAMEBRYO_NIEULERROTKEY_H

#include "Gamebryo2.0/CORELIBS/NiAnimation/NiAnimationKey.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiFloatKey.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiRotKey.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiColor.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiQuaternion.h"
#include "Types.h"

// Type location src: OR PDB.
// CLASS NiEulerRotKey. Name src: Gamebryo 1.2.2.6
class NiEulerRotKey : public NiRotKey
{
    NiDeclareAnimationStream;
public:
    // Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006BE430 XB1.2.1 ? PC1.2 0x009597D0 PC1.1 0x006EBAD0 PC1.0 0x006EBCA0 XB1.0 ?.
    NiEulerRotKey();
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    ~NiEulerRotKey();
    // Name & locals src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x006BE490 XB1.2.1 0x8265D4B0 PC1.2 0x00959830 PC1.1 0x006EBB10 PC1.0 0x006EBCE0 XB1.0 ?.
    void CleanUp();
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiFloatKey* GetKeys(UInt8 index) const;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    UInt32 GetNumKeys(UInt8 index) const;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiAnimationKey::KeyType GetType(UInt8 index) const;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    UInt8 GetKeySize(UInt8 index) const;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetKeys(UInt8 index, NiFloatKey* keys);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetNumKeys(UInt8 index, UInt32 count);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetType(UInt8 index, NiAnimationKey::KeyType type);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x006D3100 XB1.2.1 0x82679228 PC1.2 0x0096DF90 PC1.1 0x00773060 PC1.0 0x00773300 XB1.0 ?.
    void Initialize(NiFloatKey* xKeys, UInt32 xCount, NiAnimationKey::KeyType xType,
        NiFloatKey* yKeys, UInt32 yCount, NiAnimationKey::KeyType yType,
        NiFloatKey* zKeys, UInt32 zCount, NiAnimationKey::KeyType zType);

protected:
    UInt32 m_uiNumKeys[3];  // Name src: Gamebryo 1.2.2.6
    NiAnimationKey::KeyType m_eType[3];  // Name src: Gamebryo 1.2.2.6
    UInt8 m_ucSizes[3];  // Name src: Gamebryo 1.2.2.6
    NiFloatKey* m_apkKeys[3];  // Name src: Gamebryo 1.2.2.6
    UInt32 m_uiLastIdx[3];  // Name src: Gamebryo 1.2.2.6

public:
    // Name src: OR PDB. Body: Gamebryo 2.3 donor.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void ReplaceKeys(unsigned char ucIndex, unsigned int uiNumKeys,
            NiFloatKey* pkKeys);
};

#include "Gamebryo2.0/CORELIBS/NiAnimation/NiEulerRotKey.inl"


#endif

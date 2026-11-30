// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiAnimation/NiColorKey.h).
#ifndef GAMEBRYO_NICOLORKEY_H
#define GAMEBRYO_NICOLORKEY_H

#include "Gamebryo2.0/CORELIBS/NiAnimation/NiAnimationKey.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiColor.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiQuaternion.h"
#include "Types.h"

// Type location src: OR PDB.
// CLASS NiColorKey. Name src: Gamebryo 1.2.2.6
class NiColorKey : public NiAnimationKey
{
    NiDeclareAnimationStream;
protected:
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiColorKey();
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiColorKey(float time, const NiColorA& color);
public:
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    ~NiColorKey();
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    const NiColorA& GetColor() const;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiColorKey* GetKeyAt(UInt32 index, UInt8 size);
    static NiColorA GenInterp(float fTime, NiColorKey* pkKeys, KeyType eType,
        unsigned int uiNumKeys, unsigned int& uiLastIdx, unsigned char ucSize);
protected:
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (+NiColorKey::).
    // FUNCTION PC1.2.1 0x006BE280 XB1.2.1 0x826654D8 PC1.2 0x00959630 PC1.1 0x006EB900 PC1.0 0x006EBB00 XB1.0 ?.
    static NiColorA GenInterpDefault(float fTime, NiColorKey* pkKeys, KeyType eType,
        UInt32 uiNumKeys, UInt8 ucSize);
public:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetColor(const NiColorA& color);
protected:
    NiColorA m_Color;  // Name src: Gamebryo 1.2.2.6

public:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static unsigned char GetKeySize(KeyType eType);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static InterpFunction GetInterpFunction(KeyType eType);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static CreateFunction GetCreateFunction(KeyType eType);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static SaveFunction GetSaveFunction(KeyType eType);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static EqualFunction GetEqualFunction(KeyType eType);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static CopyFunction GetCopyFunction(KeyType eType);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static ArrayFunction GetArrayFunction(KeyType eType);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static DeleteFunction GetDeleteFunction(KeyType eType);
protected:
    // GLOBAL PC1.2.1 0x00B3C4E8 XB1.2.1 ? PC1.2 0x00BA70F0 PC1.1 0x00B01228 PC1.0 0x00AE75A8 XB1.0 ?. Name src: OR PDB
    static NiColorA ms_kDefault;

public:
    // Name src: OR PDB. Body: Gamebryo 2.3 donor.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static void SetDefault(const NiColorA& kDefault);
};

// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline NiColorA NiColorKeyGenInterp(float time, void* keys, UInt32 type,
    UInt32 count, UInt32* lastIndex, UInt8 keySize)
{
    return NiColorKey::GenInterp(time, (NiColorKey*)keys, (NiColorKey::KeyType)type, count, *lastIndex, keySize);
}

#include "Gamebryo2.0/CORELIBS/NiAnimation/NiColorKey.inl"

// Name src: OR PDB. Body: Gamebryo 2.3 donor.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiColorKey::SetDefault(const NiColorA& kDefault)
{
    ms_kDefault = kDefault;
}

#endif

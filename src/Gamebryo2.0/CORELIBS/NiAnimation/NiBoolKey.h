// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiAnimation/NiBoolKey.h).
#ifndef GAMEBRYO_NIBOOLKEY_H
#define GAMEBRYO_NIBOOLKEY_H

#include "Gamebryo2.0/CORELIBS/NiAnimation/NiAnimationKey.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiColor.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiQuaternion.h"
#include "Types.h"

// Type location src: OR PDB.
// CLASS NiBoolKey. Name src: Gamebryo 1.2.2.6
class NiBoolKey : public NiAnimationKey
{
    NiDeclareAnimationStream;
protected:
    // GLOBAL PC1.2.1 0x00B3C468 XB1.2.1 0x82A86432 PC1.2 0x00BA7070 PC1.1 0x00B011C8 PC1.0 0x00AE7548 XB1.0 ?. Name src: OR PDB
    static bool ms_bDefault;
public:
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    ~NiBoolKey();
protected:
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiBoolKey();
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiBoolKey(float time, const bool value);
public:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetBool(bool v);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiBoolKey* GetKeyAt(UInt32 index, UInt8 size);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    const bool GetBool() const;
    // Name & args src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x006BDBA0 XB1.2.1 0x82663610 PC1.2 0x00958F80 PC1.1 0x006EB2C0 PC1.0 0x006EB490 XB1.0 ?.
    static bool GenInterp(float fTime, NiBoolKey* pkKeys, KeyType eType,
        unsigned int uiNumKeys, unsigned int& uiLastIdx, unsigned char ucSize);
protected:
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (+NiBoolKey::).
    // FUNCTION PC1.2.1 0x006BDDC0 XB1.2.1 0x826637C0 PC1.2 0x009591A0 PC1.1 0x006EB490 PC1.0 0x006EB660 XB1.0 ?.
    static bool GenInterpDefault(float fTime, NiBoolKey* pkKeys, KeyType eType,
        UInt32 uiNumKeys, UInt8 ucSize);

    bool m_bBool;  // Name src: Gamebryo 1.2.2.6

public:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static unsigned char GetKeySize(KeyType eType);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static InterpFunction GetInterpFunction (KeyType eType);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static CreateFunction GetCreateFunction (KeyType eType);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static EqualFunction GetEqualFunction (KeyType eType);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static CopyFunction GetCopyFunction (KeyType eType);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static ArrayFunction GetArrayFunction (KeyType eType);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static DeleteFunction GetDeleteFunction (KeyType eType);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static InsertFunction GetInsertFunction (KeyType eType);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static FillDerivedValsFunction GetFillDerivedFunction(KeyType eType);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static SaveFunction GetSaveFunction (KeyType eType);
};

// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline bool NiBoolKeyGenInterp(float time, void* keys, UInt32 type,
    UInt32 count, UInt32* lastIndex, UInt8 keySize)
{
    return NiBoolKey::GenInterp(time, (NiBoolKey*)keys, (NiBoolKey::KeyType)type, count, *lastIndex, keySize);
}

#include "Gamebryo2.0/CORELIBS/NiAnimation/NiBoolKey.inl"

#endif

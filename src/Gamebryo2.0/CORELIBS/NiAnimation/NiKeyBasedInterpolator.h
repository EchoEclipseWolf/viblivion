// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiAnimation/NiKeyBasedInterpolator.h).
#ifndef GAMEBRYO_NIKEYBASEDINTERPOLATOR_H
#define GAMEBRYO_NIKEYBASEDINTERPOLATOR_H

#include "Gamebryo2.0/CORELIBS/NiAnimation/NiAnimationKey.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiInterpolator.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"

class NiAnimationKey;

class NiStream;

class NiCloningProcess;

class NiObject;

// Type location src: OR PDB.
// CLASS NiKeyBasedInterpolator. Name src: EXE
class NiKeyBasedInterpolator : public NiInterpolator
{
protected:
    // Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006EC220 XB1.2.1 0x82694E10 PC1.2 0x00986A60 PC1.1 0x007DBC60 PC1.0 0x007DBC10 XB1.0 ?.
    NiKeyBasedInterpolator();
public:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x006EC240 XB1.2.1 0x82694E68 PC1.2 0x00986A80 PC1.1 0x007DBC80 PC1.0 0x007DBC30 XB1.0 ?.
    NiDeclareRTTI;
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006EC2B0 XB1.2.1 0x8262C8C0 PC1.2 0x008FE1B0 PC1.1 0x007B6BE0 PC1.0 0x007B6B30 XB1.0 ?.
    virtual void LoadBinary(NiStream& stream);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006EC2C0 XB1.2.1 0x827B6D18 PC1.2 F0x0091C400 PC1.1 0x00770820 PC1.0 F0x007AF4B0 XB1.0 ?.
    virtual bool RegisterStreamables(NiStream& stream);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006EC2D0 XB1.2.1 0x82609DE8 PC1.2 0x00986AF0 PC1.1 F0x007DEE90 PC1.0 F0x007E51D0 XB1.0 ?.
    virtual void LinkObject(NiStream& stream);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x006EC2D0 XB1.2.1 ? PC1.2 F0x00986AF0 PC1.1 F0x007DEE90 PC1.0 F0x007E51D0 XB1.0 ?.
    virtual void SaveBinary(NiStream& kStream);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006EC2E0 XB1.2.1 0x827C9580 PC1.2 F0x00711F60 PC1.1 F0x0076EF50 PC1.0 F0x0076F290 XB1.0 ?.
    virtual bool IsEqual(NiObject* object);
    // Name src: EXE. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x006EC460 XB1.2.1 0x826950B0 PC1.2 0x00986C70 PC1.1 0x007DBE00 PC1.0 0x007DBDB0 XB1.0 ?.
    virtual void GetViewerStrings(NiViewerStringsArray* pkStrings);
    virtual UInt16 GetKeyChannelCount() const = 0;
    virtual UInt32 GetKeyCount(UInt16 usChannel) const = 0;
    virtual NiAnimationKey::KeyType GetKeyType(UInt16 usChannel) const = 0;
    virtual NiAnimationKey::KeyContent GetKeyContent(UInt16 usChannel) const = 0;
    virtual NiAnimationKey* GetKeyArray(UInt16 usChannel) const = 0;
    virtual UInt8 GetKeyStride(UInt16 usChannel) const = 0;
    virtual bool GetChannelPosed(UInt16 usChannel) const = 0;
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006EC320 XB1.2.1 0x82694F38 PC1.2 0x00986B30 PC1.1 0x007DBCF0 PC1.0 0x007DBCA0 XB1.0 ?.
    virtual void GetActiveTimeRange(float& fBeginKeyTime, float& fEndKeyTime) const;
    // Name & args src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x006EC260 XB1.2.1 0x82694ED8 PC1.2 0x00986AA0 PC1.1 0x007DBCA0 PC1.0 0x007DBC50 XB1.0 ?.
    NiAnimationKey* GetKeyAt(UInt32 uiWhichKey, UInt16 usChannel) const;
    // Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006EC250 XB1.2.1 0x82694E50 PC1.2 0x00986A90 PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    virtual ~NiKeyBasedInterpolator();

protected:
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006EC2A0 XB1.2.1 0x82694E60 PC1.2 0x00986AE0 PC1.1 0x007B6BD0 PC1.0 0x007B6B20 XB1.0 ?.
    void CopyMembers(NiKeyBasedInterpolator* dest,
        NiCloningProcess& cloning);

public:
    // Name src: OR PDB. Body: Gamebryo 2.3 donor.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiAnimationKey* GetAnim(unsigned int &uiNumKeys,
            NiAnimationKey::KeyType &eType, unsigned char &ucSize,
            unsigned short usChannel = 0) const;

    // Name src: OR PDB. Body: Gamebryo 2.3 donor.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void FillDerivedValues(unsigned short usChannel);
};

// Name src: OR PDB. Body: Gamebryo 2.3 donor.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline NiAnimationKey* NiKeyBasedInterpolator::GetAnim(unsigned int &uiNumKeys, 
    NiAnimationKey::KeyType &eType, unsigned char &ucSize,
    unsigned short usChannel) const
{
    uiNumKeys = GetKeyCount(usChannel);
    eType = GetKeyType(usChannel);
    ucSize = GetKeyStride(usChannel);
    return GetKeyArray(usChannel);
}

// Name src: OR PDB. Body: Gamebryo 2.3 donor.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiKeyBasedInterpolator::FillDerivedValues(unsigned short usChannel)
{
    unsigned int uiNumKeys; 
    NiAnimationKey::KeyType eType;
    unsigned char ucSize;

    NiAnimationKey* pkKeys = GetAnim(uiNumKeys, eType, ucSize,
        usChannel);

    NiAnimationKey::FillDerivedValsFunction pDerived;

    pDerived = NiAnimationKey::GetFillDerivedFunction(
        GetKeyContent(usChannel), eType);

    (*pDerived)(pkKeys, uiNumKeys, ucSize);
}

#endif

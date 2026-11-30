// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiAnimation/NiSequenceStreamHelper.h).
#ifndef GAMEBRYO_NISEQUENCESTREAMHELPER_H
#define GAMEBRYO_NISEQUENCESTREAMHELPER_H

#include "Gamebryo2.0/CORELIBS/NiMain/NiObjectNET.h"

// Deprecated NetImmerse 4.0 KF container. It adds no storage to NiObjectNET;
// its distinct RTTI is the format discriminator used during conversion.
// Type location src: OR PDB.
// CLASS NiSequenceStreamHelper. Name src: EXE
class NiSequenceStreamHelper : public NiObjectNET
{
public:
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006D7D90 XB1.2.1 ? PC1.2 0x00974410 PC1.1 0x00777DE0 PC1.0 0x00778070 XB1.0 ?.
    static NiObject* CreateObject();
protected:
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiSequenceStreamHelper() {}
public:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x006D7D80 XB1.2.1 ? PC1.2 0x00974400 PC1.1 0x00777DD0 PC1.0 0x00778060 XB1.0 ?.
    NiDeclareRTTI;
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x006D7E00 XB1.2.1 ? PC1.2 F0x008CC380 PC1.1 F0x00777E80 PC1.0 F0x00778110 XB1.0 ?.
    virtual bool IsEqual(NiObject* object);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x006D7DF0 XB1.2.1 ? PC1.2 F0x008CC360 PC1.1 F0x00777E50 PC1.0 F0x007780E0 XB1.0 ?.
    virtual void LinkObject(NiStream& stream);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x00700A70 XB1.2.1 ? PC1.2 F0x00974480 PC1.1 F0x00777E60 PC1.0 F0x007780F0 XB1.0 ?.
    virtual bool RegisterStreamables(NiStream& stream);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x00700A80 XB1.2.1 ? PC1.2 F0x008CC370 PC1.1 F0x00777E70 PC1.0 F0x00778100 XB1.0 ?.
    virtual void SaveBinary(NiStream& stream);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x00700FC0 XB1.2.1 ? PC1.2 F0x00974470 PC1.1 F0x00777E40 PC1.0 F0x007780D0 XB1.0 ?.
    virtual void LoadBinary(NiStream& stream);
};

#endif

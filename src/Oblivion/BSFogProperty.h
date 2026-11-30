// File src: OR PDB (W:/Altar/Oblivion/Sources/VtsNullRenderer/BSFogProperty.h).
#ifndef GAME_BSFOGPROPERTY_H
#define GAME_BSFOGPROPERTY_H

#include "Gamebryo2.0/CORELIBS/NiMain/NiFogProperty.h"

// Type location src: OR PDB.
// CLASS BSFogProperty. Name src: EXE
class BSFogProperty : public NiFogProperty
{
public:
    // Name src: Gamebryo 1.2.2.6. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x007C8270 XB1.2.1 ? PC1.2 0x007D6F60 PC1.1 0x00870900 PC1.0 0x008706F0 XB1.0 ?.
    void SetDepth(float afDepth);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x007C8260 XB1.2.1 0x826EAE78 PC1.2 0x007D6F50 PC1.1 0x008708F0 PC1.0 0x008706E0 XB1.0 ?.
    NiDeclareRTTI;

    // FUNCTION PC1.2.1 0x007C82A0 XB1.2.1 0x826EAE88 PC1.2 0x007D6FC0 PC1.1 0x00870930 PC1.0 0x00870720 XB1.0 ?.
    BSFogProperty();
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 0x008708E0 PC1.0 0x008706D0 XB1.0 ? BSFogProperty::~BSFogProperty.
    virtual ~BSFogProperty() {}
    // Name src: Gamebryo 1.2.2.6. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x007C8330 XB1.2.1 0x826EAF50 PC1.2 0x007D7050 PC1.1 0x00870990 PC1.0 0x00870780 XB1.0 ?.
    virtual NiObject* CreateClone(NiCloningProcess& cloning);
    // Name src: EXE. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x007C83B0 XB1.2.1 0x826EAFA0 PC1.2 0x007D70D0 PC1.1 0x00870A30 PC1.0 0x00870820 XB1.0 ?.
    virtual void GetViewerStrings(NiViewerStringsArray* strings);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetDistance(float afStart, float afEnd)
    {
        Start = afStart;
        End = afEnd;
    }

    float Start; // 2C. Name src: OR PDB
    float End;   // 30. Name src: OR PDB
};

#endif

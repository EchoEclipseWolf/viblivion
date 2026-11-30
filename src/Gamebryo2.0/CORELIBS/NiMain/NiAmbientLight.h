// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiMain/NiAmbientLight.h).
#ifndef GAMEBRYO_NIAMBIENTLIGHT_H
#define GAMEBRYO_NIAMBIENTLIGHT_H

#include "Gamebryo2.0/CORELIBS/NiMain/NiAVObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiColor.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiLight.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint3.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"

class NiCloningProcess;

class NiStream;

class NiObject;

// Type location src: OR PDB.
// CLASS NiAmbientLight. Name src: EXE
class NiAmbientLight : public NiLight
{
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiAmbientLight() {}
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 F0x006F7070 XB1.2.1 ? PC1.2 F0x009567E0 PC1.1 F0x008868F0 PC1.0 F0x00818730 XB1.0 ?.
    virtual EffectType GetEffectType() const { return AMBIENT_LIGHT; }
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00742210 XB1.2.1 0x82628A90 PC1.2 0x008FFAB0 PC1.1 0x007E76E0 PC1.0 0x007E7580 XB1.0 ?.
    static NiObject* CreateObject();
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x00742200 XB1.2.1 ? PC1.2 0x008FFAA0 PC1.1 0x007E76D0 PC1.0 0x007E7570 XB1.0 ?.
    NiDeclareRTTI;
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x007422A0 XB1.2.1 0x82628B68 PC1.2 0x008FFB10 PC1.1 0x007E7790 PC1.0 0x007E7640 XB1.0 ?.
    virtual NiObject* CreateClone(NiCloningProcess& kCloning);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00742270 XB1.2.1 0x82628AF8 PC1.2 0x008E5240 PC1.1 0x007E7740 PC1.0 0x007E75E0 XB1.0 ?.
    virtual void LoadBinary(NiStream& stream);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00742280 XB1.2.1 0x82628B00 PC1.2 0x008E5250 PC1.1 0x007E7750 PC1.0 0x007E75F0 XB1.0 ?.
    virtual void LinkObject(NiStream& stream);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x007254F0 XB1.2.1 0x8260E0A8 PC1.2 0x008E5260 PC1.1 0x007E7760 PC1.0 0x007E7600 XB1.0 ?.
    virtual bool RegisterStreamables(NiStream& stream);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00742290 XB1.2.1 ? PC1.2 0x008E5270 PC1.1 0x007E40E0 PC1.0 0x007E7630 XB1.0 ?.
    virtual void SaveBinary(NiStream& stream);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00719860 XB1.2.1 ? PC1.2 0x008E5280 PC1.1 0x007E7780 PC1.0 0x007E7620 XB1.0 ?.
    virtual bool IsEqual(NiObject* object);
    // Name src: EXE. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x00742320 XB1.2.1 0x82628BC8 PC1.2 0x008FFB90 PC1.1 0x007E7810 PC1.0 0x007E76C0 XB1.0 ?.
    virtual void GetViewerStrings(NiViewerStringsArray* pStrings);

protected:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void CopyMembers(NiAmbientLight* pkDest, NiCloningProcess& kCloning);
};

#endif

// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiMain/NiLinesData.h).
#ifndef GAMEBRYO_NILINESDATA_H
#define GAMEBRYO_NILINESDATA_H

#include "Gamebryo2.0/CORELIBS/NiMain/NiAdditionalGeometryData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiBool.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiBound.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiGeometryData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint3.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSmartPointer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTArray.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiParticleInfo.h"

class NiObject;

class NiStream;

// Type location src: OR PDB.
// CLASS NiLinesData. Name src: EXE
class NiLinesData : public NiGeometryData
{
public:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiBool* GetFlags() { return m_pkFlags; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    const NiBool* GetFlags() const { return m_pkFlags; }
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00732B00 XB1.2.1 0x8262BF80 PC1.2 0x00902BD0 PC1.1 0x007B3AC0 PC1.0 0x007B3C30 XB1.0 ?.
    static NiObject* CreateObject();
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x00732AF0 XB1.2.1 0x8262C0B0 PC1.2 0x00902BC0 PC1.1 0x007B3A90 PC1.0 0x007B3C00 XB1.0 ?.
    NiDeclareRTTI;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 F0x0060D0A0 XB1.2.1 ? PC1.2 F0x009569D0 PC1.1 F0x005287E0 PC1.0 F0x00463110 XB1.0 ?.
    virtual void CalculateNormals() {}
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 2.3.0.1 (NIASSERT -> assert).
    // FUNCTION PC1.2.1 0x00732C50 XB1.2.1 0x8262C128 PC1.2 0x00902D10 PC1.1 0x007B3BD0 PC1.0 0x007B3D50 XB1.0 ?.
    virtual void LoadBinary(NiStream& kStream);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x00732E00 XB1.2.1 0x82633FC0 PC1.2 0x00902EC0 PC1.1 0x007DF500 PC1.0 F0x00765E80 XB1.0 ?.
    virtual void LinkObject(NiStream& stream);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00732B80 XB1.2.1 0x8262BFF0 PC1.2 0x00902ED0 PC1.1 0x007DF510 PC1.0 0x007B3CA0 XB1.0 ?.
    virtual bool RegisterStreamables(NiStream& stream);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00732CA0 XB1.2.1 0x8262C198 PC1.2 0x00902D60 PC1.1 0x007B3C20 PC1.0 0x007B3DA0 XB1.0 ?.
    virtual void SaveBinary(NiStream& kStream);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00732B90 XB1.2.1 0x8262BFF8 PC1.2 0x00902C50 PC1.1 0x007B3B30 PC1.0 0x007B3CB0 XB1.0 ?.
    virtual bool IsEqual(NiObject* pkObject);
    // Name src: EXE. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x00732CE0 XB1.2.1 0x8262C1F8 PC1.2 0x00902DA0 PC1.1 0x007B3C60 PC1.0 0x007B3DE0 XB1.0 ?.
    virtual void GetViewerStrings(NiViewerStringsArray* pkStrings);
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiLinesData() : m_pkFlags(0) {}
    // Args src: OR PDB. Locals src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x00732A30 XB1.2.1 0x8262BEE0 PC1.2 0x00902B00 PC1.1 0x007B39D0 PC1.0 0x007B3B40 XB1.0 ?.
    NiLinesData(UInt16 vertices, NiPoint3* vertex, NiColorA* color,
        NiPoint2* texture, UInt16 textureSets, DataFlags nbtMethod,
        UInt8* flags);
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 0x007B3AA0 PC1.0 0x007B3C10 XB1.0 ?.
    virtual ~NiLinesData();

protected:
    NiBool* m_pkFlags;                   // 40. Name src: Gamebryo 1.2.2.6

public:
    // Name src: OR PDB. Body: Gamebryo 2.3 donor.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetData(NiBool* pkFlags);
};

// Name src: OR PDB. Body: Gamebryo 2.3 donor.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiLinesData::SetData(NiBool* pkFlags)
{
    m_pkFlags = pkFlags;
}

#endif

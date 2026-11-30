// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiMain/NiTriStripsData.h).
#ifndef GAMEBRYO_NITRISTRIPSDATA_H
#define GAMEBRYO_NITRISTRIPSDATA_H

#include "Gamebryo2.0/CORELIBS/NiMain/NiAdditionalGeometryData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiBound.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiGeometryData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint3.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSmartPointer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTArray.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriBasedGeomData.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiParticleInfo.h"

class NiStream;

class NiObject;

// Type location src: OR PDB.
// CLASS NiTriStripsData. Name src: EXE
class NiTriStripsData : public NiTriBasedGeomData
{
    friend class NiDX9Renderer;
public:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    UInt16* GetStripLengths() const { return m_pusStripLengths; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    UInt16* GetStripLists() const { return m_pusStripLists; }
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00719E00 XB1.2.1 0x8260D410 PC1.2 0x008E57F0 PC1.1 0x00731710 PC1.0 0x00731920 XB1.0 ?.
    static NiObject* CreateObject();
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x00719D10 XB1.2.1 0x8260D4F0 PC1.2 0x008E5700 PC1.1 0x00731620 PC1.0 0x00731830 XB1.0 ?.
    NiDeclareRTTI;
    // Name & args src: Gamebryo 1.2.2.6. Locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0071A130 XB1.2.1 0x8260D850 PC1.2 0x008E5B00 PC1.1 0x00731A30 PC1.0 0x00731C20 XB1.0 ?.
    virtual void LoadBinary(NiStream& kStream);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0071A2A0 XB1.2.1 0x8260DA38 PC1.2 0x008E5C70 PC1.1 0x00731B80 PC1.0 0x00731D70 XB1.0 ?.
    virtual void SaveBinary(NiStream& kStream);
    // Name src: EXE. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x0071A380 XB1.2.1 0x8260DB30 PC1.2 0x008E5D50 PC1.1 0x00731C50 PC1.0 0x00731E40 XB1.0 ?.
    virtual void GetViewerStrings(NiViewerStringsArray* pkStrings);
    // Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00719D20 XB1.2.1 0x8260D300 PC1.2 0x008E5710 PC1.1 0x00731630 PC1.0 0x00731840 XB1.0 ?.
    NiTriStripsData();
    // Args src: OR PDB. Locals src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x00719CB0 XB1.2.1 0x8260D2A0 PC1.2 0x008E56A0 PC1.1 0x007315C0 PC1.0 0x007317D0 XB1.0 ?.
    NiTriStripsData(UInt16 usVertices, NiPoint3* pkVertex, NiPoint3* pkNormal,
        NiColorA* pkColor, NiPoint2* pkTexture, UInt16 usNumTextureSets,
        DataFlags eNBTMethod, UInt16 usTriangles, UInt16 usStrips,
        UInt16* pusStripLengths, UInt16* pusStripLists);
    // FUNCTION PC1.2.1 0x00719F80 XB1.2.1 0x8260D660 PC1.2 0x008E5970 PC1.1 0x007318A0 PC1.0 0x00731A90 XB1.0 ?.
    virtual ~NiTriStripsData();
    // Name src: Gamebryo 1.2.2.6. Args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x00732F80 XB1.2.1 0x8262C578 PC1.2 0x00903050 PC1.1 0x007B4BB0 PC1.0 0x007B4CD0 XB1.0 ?.
    virtual void CalculateNormals();
    // Name & args src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x00719D40 XB1.2.1 0x8260D350 PC1.2 0x008E5730 PC1.1 0x00731650 PC1.0 0x00731860 XB1.0 ?.
    virtual void GetTriangleIndices(UInt16 i, UInt16& i0,
        UInt16& i1, UInt16& i2) const;
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00719DC0 XB1.2.1 0x8260D500 PC1.2 0x008E57B0 PC1.1 0x007316D0 PC1.0 0x007318E0 XB1.0 ?.
    virtual void GetStripData(UInt16& usStrips, const UInt16*& pusStripLengths,
        const UInt16*& pusTriList, UInt32& uiStripLengthSum) const;
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00719F20 XB1.2.1 0x8260D618 PC1.2 0x008E5910 PC1.1 0x00731840 PC1.0 0x00731A30 XB1.0 ?.
    virtual UInt32 GetBlockAllocationSize() const;
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00719E80 XB1.2.1 0x8260D538 PC1.2 0x008E5870 PC1.1 0x007317A0 PC1.0 0x00731990 XB1.0 ?.
    virtual bool IsEqual(NiObject* pkObject);
    // Name src: inferred.
    // FUNCTION PC1.2.1 0x00719F40 XB1.2.1 0x8260D490 PC1.2 0x008E5930 PC1.1 0x00731870 PC1.0 0x00731A60 XB1.0 ?.
    void SetStripArrays(UInt16 strips, UInt16* stripLengths, UInt16* stripLists);
    // Name & args src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x0071A040 XB1.2.1 0x8260D718 PC1.2 0x008E5A30 PC1.1 0x00731950 PC1.0 0x00731B40 XB1.0 ?.
    void Replace(UInt16 usStrips, UInt16* pusStripLengths, UInt16* pusStripLists);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x0071FDC0 XB1.2.1 ? PC1.2 F0x008EB740 PC1.1 F0x00731780 PC1.0 F0x007AD480 XB1.0 ?.
    virtual void LinkObject(NiStream& stream);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x0071FDD0 XB1.2.1 ? PC1.2 F0x008EB750 PC1.1 F0x00731790 PC1.0 F0x007AD490 XB1.0 ?.
    virtual bool RegisterStreamables(NiStream& stream);

    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    UInt16 GetStripLengthSum() const
    { return m_usTriangles + 2 * m_usStrips; }

protected:
    UInt16 m_usStrips;                   // 44. Name src: Gamebryo 1.2.2.6
    UInt16* m_pusStripLengths;           // 48. Name src: Gamebryo 1.2.2.6
    UInt16* m_pusStripLists;             // 4C. Name src: Gamebryo 1.2.2.6

public:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    unsigned short GetStripCount() const;
};

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline unsigned short NiTriStripsData::GetStripCount() const
{
    return m_usStrips;
}

#endif

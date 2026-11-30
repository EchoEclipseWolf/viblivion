// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiMain/NiTriBasedGeomData.h).
#ifndef GAMEBRYO_NITRIBASEDGEOMDATA_H
#define GAMEBRYO_NITRIBASEDGEOMDATA_H

#include "Gamebryo2.0/CORELIBS/NiMain/NiAdditionalGeometryData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiBound.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiGeometryData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPlane.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint3.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSmartPointer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTArray.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiParticleInfo.h"

class NiStream;

class NiObject;

// Type location src: OR PDB.
// CLASS NiTriBasedGeomData. Name src: EXE
class NiTriBasedGeomData : public NiGeometryData
{
    friend class NiDX9Renderer;
    friend class bhkPackedNiTriStripsShape;
public:
    enum { TRIANGLE_INDEX_MASK = 0x10, TRIANGLE_COUNT_MASK = 0x20 };
protected:
    // Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00732DD0 XB1.2.1 0x8262C2E8 PC1.2 0x00902E90 PC1.1 0x007B4E00 PC1.0 0x00765E50 XB1.0 ?.
    NiTriBasedGeomData();
    // Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00732D70 XB1.2.1 0x8262C2A0 PC1.2 0x00902E30 PC1.1 0x007B4DA0 PC1.0 0x00765DF0 XB1.0 ?.
    NiTriBasedGeomData(unsigned short vertices,
        NiPoint3* vertex, NiPoint3* normal, NiColorA* color, NiPoint2* texture,
        unsigned short textureSets, DataFlags nbtMethod,
        unsigned short triangles);
public:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x00732DC0 XB1.2.1 0x8262C3A0 PC1.2 0x00902E80 PC1.1 0x007B4DF0 PC1.0 0x00765E40 XB1.0 ?.
    NiDeclareRTTI;
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00732E70 XB1.2.1 0x8262C410 PC1.2 0x00902F40 PC1.1 0x007B4E80 PC1.0 0x00765EE0 XB1.0 ?.
    virtual void LoadBinary(NiStream& kStream);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00732EB0 XB1.2.1 0x8262C470 PC1.2 0x00902F80 PC1.1 0x007B4EC0 PC1.0 0x00765F20 XB1.0 ?.
    virtual void SaveBinary(NiStream& stream);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00732E10 XB1.2.1 0x8262C340 PC1.2 0x00902EE0 PC1.1 0x007B4E30 PC1.0 0x00765E90 XB1.0 ?.
    virtual bool IsEqual(NiObject* pkObject);
    // Name src: EXE. Args src: OR PDB. Body src: Gamebryo 1.2.2.6 (NiTriBasedGeomData::m_RTTI -> ms_RTTI).
    // FUNCTION PC1.2.1 0x00732EF0 XB1.2.1 0x8262C4D0 PC1.2 0x00902FC0 PC1.1 0x007B4F00 PC1.0 0x00765F60 XB1.0 ?.
    virtual void GetViewerStrings(NiViewerStringsArray* pkStrings);
    // Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00732DF0 XB1.2.1 ? PC1.2 0x00902EB0 PC1.1 0x007B4E20 PC1.0 0x00765E70 XB1.0 ?.
    virtual ~NiTriBasedGeomData();
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 F0x0068F970 XB1.2.1 ? PC1.2 F0x0060CEB0 PC1.1 F0x004C06E0 PC1.0 F0x00465800 XB1.0 ?.
    virtual void SetActiveTriangleCount(UInt16 count);
    // Name src: Gamebryo 2.3.0.1. Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x00702950 XB1.2.1 ? PC1.2 F0x004AEE70 PC1.1 F0x004A7430 PC1.0 F0x006F8790 XB1.0 ?.
    virtual UInt16 GetActiveTriangleCount() const;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 F0x005E1850 XB1.2.1 ? PC1.2 F0x0060CEE0 PC1.1 F0x005D6250 PC1.0 F0x007C8D20 XB1.0 ?.
    virtual void GetTriangleIndices(UInt16, UInt16& index0, UInt16& index1, UInt16& index2) const;
    // Name & args src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 F0x005E1850 XB1.2.1 ? PC1.2 F0x0060CEE0 PC1.1 F0x005D6250 PC1.0 F0x007C8D20 XB1.0 ?.
    virtual void GetStripData(UInt16& usStrips, const UInt16*& pusStripLengths,
        const UInt16*& pusTriList, UInt32& uiStripLengthSum) const;
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00732E00 XB1.2.1 ? PC1.2 F0x00902EC0 PC1.1 F0x007DF500 PC1.0 0x00765E80 XB1.0 ?.
    virtual void LinkObject(NiStream& stream);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x00732B80 XB1.2.1 ? PC1.2 F0x00902ED0 PC1.1 F0x007DF510 PC1.0 F0x007B3CA0 XB1.0 ?.
    virtual bool RegisterStreamables(NiStream& stream);

    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    UInt16 GetTriangleCount() const;

protected:
    UInt16 m_usTriangles;                // 40. Name src: Gamebryo 1.2.2.6

public:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetTriangleCount(unsigned short usTriangles);
};

#include "Gamebryo2.0/CORELIBS/NiMain/NiTriBasedGeomData.inl"

#endif

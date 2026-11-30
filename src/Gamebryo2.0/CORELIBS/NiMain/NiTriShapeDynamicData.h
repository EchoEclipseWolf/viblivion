// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiMain/NiTriShapeDynamicData.h).
#ifndef GAMEBRYO_NITRISHAPEDYNAMICDATA_H
#define GAMEBRYO_NITRISHAPEDYNAMICDATA_H

#include "Gamebryo2.0/CORELIBS/NiMain/NiAdditionalGeometryData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiBound.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiGeometryData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint3.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSmartPointer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTArray.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriShapeData.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiParticleInfo.h"

class NiObject;

class NiStream;

// Type location src: OR PDB.
// CLASS NiTriShapeDynamicData. Name src: EXE
class NiTriShapeDynamicData : public NiTriShapeData
{
public:
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0072ABF0 XB1.2.1 0x82621338 PC1.2 0x008F65C0 PC1.1 0x00762760 PC1.0 0x00762870 XB1.0 ?.
    static NiObject* CreateObject();
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x0072AB70 XB1.2.1 0x82621420 PC1.2 0x008F6540 PC1.1 0x007626E0 PC1.0 0x007627F0 XB1.0 ?.
    NiDeclareRTTI;
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0072ACC0 XB1.2.1 0x82621440 PC1.2 0x008F66C0 PC1.1 0x00762840 PC1.0 0x00762970 XB1.0 ?.
    virtual void LoadBinary(NiStream& stream);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0072AD20 XB1.2.1 0x826214B0 PC1.2 0x008F6720 PC1.1 0x007628A0 PC1.0 0x007629D0 XB1.0 ?.
    virtual void SaveBinary(NiStream& stream);
    // Name src: EXE. Args src: OR PDB. Body src: Gamebryo 1.2.2.6 (NiTriShapeDynamicData::m_RTTI -> ms_RTTI).
    // FUNCTION PC1.2.1 0x0072AD80 XB1.2.1 0x82621520 PC1.2 0x008F6780 PC1.1 0x00762900 PC1.0 0x00762A30 XB1.0 ?.
    virtual void GetViewerStrings(NiViewerStringsArray* pkStrings);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0072AB80 XB1.2.1 0x82621430 PC1.2 0x008F6550 PC1.1 0x007626F0 PC1.0 0x00762800 XB1.0 ?.
    virtual void SetActiveVertexCount(UInt16 usActiveVertices);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0072ABA0 XB1.2.1 0x826212F8 PC1.2 0x008F6570 PC1.1 0x00762710 PC1.0 0x00762820 XB1.0 ?.
    virtual UInt16 GetActiveVertexCount() const;
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0072AB90 XB1.2.1 0x82621438 PC1.2 0x008F6560 PC1.1 0x00762700 PC1.0 0x00762810 XB1.0 ?.
    virtual void SetActiveTriangleCount(UInt16 usActiveTriangles);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0072ABB0 XB1.2.1 0x82621300 PC1.2 0x008F6580 PC1.1 0x00762720 PC1.0 0x00762830 XB1.0 ?.
    virtual UInt16 GetActiveTriangleCount() const;
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0072ABC0 XB1.2.1 0x82621308 PC1.2 0x008F6590 PC1.1 0x00762730 PC1.0 0x00762840 XB1.0 ?.
    virtual void GetStripData(UInt16& usStrips, const UInt16*& pusStripLengths,
        const UInt16*& pusTriList, UInt32& uiStripLengthSum) const;
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0072AC80 XB1.2.1 0x826213B0 PC1.2 0x008F6660 PC1.1 0x007627D0 PC1.0 0x00762900 XB1.0 ?.
    virtual bool IsEqual(NiObject* pkObject);
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiTriShapeDynamicData();
    // Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0072AB00 XB1.2.1 0x82621288 PC1.2 0x008F64D0 PC1.1 0x00762670 PC1.0 0x00762780 XB1.0 ?.
    NiTriShapeDynamicData(UInt16 usVertices, NiPoint3* pkVertex, NiPoint3* pkNormal,
        NiColorA* pkColor, NiPoint2* pkTexture, UInt16 usNumTextureSets,
        DataFlags eNBTMethod, UInt16 usTriangles, UInt16* pusTriList,
        UInt16 usActiveVertices, UInt16 usActiveTriangles);
    // FUNCTION PC1.2.1 F0x0071FBE0 XB1.2.1 ? PC1.2 F0x008EB560 PC1.1 F0x0073D680 PC1.0 F0x0073D830 XB1.0 ?.
    virtual ~NiTriShapeDynamicData();
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0072AC70 XB1.2.1 ? PC1.2 F0x008F6650 PC1.1 F0x007E23D0 PC1.0 F0x007628F0 XB1.0 ?.
    virtual bool RegisterStreamables(NiStream& stream);

protected:
    UInt16 m_usActiveVertices;           // 58. Name src: Gamebryo 1.2.2.6
    UInt16 m_usActiveTriangles;          // 5A. Name src: Gamebryo 1.2.2.6
public:
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x00703070 XB1.2.1 ? PC1.2 F0x008F6640 PC1.1 F0x007E23C0 PC1.0 F0x007628E0 XB1.0 ?.
    virtual void LinkObject(NiStream& stream);
};

#include "Gamebryo2.0/CORELIBS/NiMain/NiTriShapeDynamicData.inl"

#endif

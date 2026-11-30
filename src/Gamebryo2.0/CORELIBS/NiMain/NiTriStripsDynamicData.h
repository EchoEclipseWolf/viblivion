// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiMain/NiTriStripsDynamicData.h).
#ifndef GAMEBRYO_NITRISTRIPSDYNAMICDATA_H
#define GAMEBRYO_NITRISTRIPSDYNAMICDATA_H

#include "Gamebryo2.0/CORELIBS/NiMain/NiAdditionalGeometryData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiBound.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiGeometryData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint3.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSmartPointer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTArray.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriStripsData.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiParticleInfo.h"

class NiObject;

class NiStream;

// Type location src: OR PDB.
// CLASS NiTriStripsDynamicData. Name src: EXE
class NiTriStripsDynamicData : public NiTriStripsData
{
public:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x0073B520 XB1.2.1 0x82636EC8 PC1.2 0x008FEA90 PC1.1 0x007E2350 PC1.0 0x007E2280 XB1.0 ?.
    static NiObject* CreateObject();
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x0073B490 XB1.2.1 0x82636FB0 PC1.2 0x008FEA00 PC1.1 0x007E22C0 PC1.0 0x007E21F0 XB1.0 ?.
    NiDeclareRTTI;
    // Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
    // FUNCTION PC1.2.1 0x0073B5E0 XB1.2.1 0x82637038 PC1.2 0x008FEB70 PC1.1 0x007E2450 PC1.0 0x007E2360 XB1.0 ?.
    virtual void LoadBinary(NiStream& kStream);
    // Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
    // FUNCTION PC1.2.1 0x0073B640 XB1.2.1 0x826370A8 PC1.2 0x008FEBD0 PC1.1 0x007E24B0 PC1.0 0x007E23C0 XB1.0 ?.
    virtual void SaveBinary(NiStream& kStream);
    // Name src: EXE. Args src: OR PDB.
    // FUNCTION PC1.2.1 0x0073B6A0 XB1.2.1 0x82637118 PC1.2 0x008FEC30 PC1.1 0x007E2510 PC1.0 0x007E2420 XB1.0 ?.
    virtual void GetViewerStrings(NiViewerStringsArray* pkStrings);
    // Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
    // FUNCTION PC1.2.1 0x0073B4A0 XB1.2.1 0x82636FC0 PC1.2 0x008FEA10 PC1.1 0x007E22D0 PC1.0 0x007E2200 XB1.0 ?.
    virtual void SetActiveVertexCount(UInt16 usActiveVertices);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x0073B4D0 XB1.2.1 0x82636E90 PC1.2 0x008FEA40 PC1.1 0x007E2300 PC1.0 0x007E2230 XB1.0 ?.
    virtual UInt16 GetActiveVertexCount() const;
    // Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
    // FUNCTION PC1.2.1 0x0073B4B0 XB1.2.1 0x82636FC8 PC1.2 0x008FEA20 PC1.1 0x007E22E0 PC1.0 0x007E2210 XB1.0 ?.
    virtual void SetActiveTriangleCount(UInt16 usActiveTriangles);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x0073B4E0 XB1.2.1 0x82636E98 PC1.2 0x008FEA50 PC1.1 0x007E2310 PC1.0 0x007E2240 XB1.0 ?.
    virtual UInt16 GetActiveTriangleCount() const;
    // Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
    // FUNCTION PC1.2.1 0x0073B4F0 XB1.2.1 0x82636EA0 PC1.2 0x008FEA60 PC1.1 0x007E2320 PC1.0 0x007E2250 XB1.0 ?.
    virtual void GetStripData(UInt16& usStrips, const UInt16*& pusStripLengths,
        const UInt16*& pusTriList, UInt32& uiStripLengthSum) const;
    // Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
    // FUNCTION PC1.2.1 0x0073B5A0 XB1.2.1 0x82636F40 PC1.2 0x008FEB10 PC1.1 0x007E23E0 PC1.0 0x007E22F0 XB1.0 ?.
    virtual bool IsEqual(NiObject* pkObject);
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiTriStripsDynamicData();
    // Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x0073B430 XB1.2.1 0x82636E20 PC1.2 0x008FE9A0 PC1.1 0x007E2260 PC1.0 0x007E2190 XB1.0 ?.
    NiTriStripsDynamicData(UInt16 usVertices, NiPoint3* pkVertex,
        NiPoint3* pkNormal, NiColorA* pkColor, NiPoint2* pkTexture,
        UInt16 usNumTextureSets, DataFlags eNBTMethod, UInt16 usTriangles,
        UInt16 usStrips, UInt16* pusStripLengths, UInt16* pusStripLists,
        UInt16 usActiveVertices, UInt16 usActiveTriangles);
    // FUNCTION PC1.2.1 F0x00719F80 XB1.2.1 ? PC1.2 F0x008E5970 PC1.1 0x007E2440 PC1.0 0x007E2350 XB1.0 ?.
    virtual ~NiTriStripsDynamicData();

protected:
    UInt16 m_usActiveVertices;           // 50. Name src: OR PDB
    UInt16 m_usActiveTriangles;          // 52. Name src: OR PDB
public:
    // Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
    // FUNCTION PC1.2.1 F0x00703070 XB1.2.1 ? PC1.2 F0x008F6640 PC1.1 F0x007E23C0 PC1.0 F0x007628E0 XB1.0 ?.
    virtual void LinkObject(NiStream& stream);
    // Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
    // FUNCTION PC1.2.1 F0x0072AC70 XB1.2.1 ? PC1.2 F0x008F6650 PC1.1 F0x007E23D0 PC1.0 F0x007628F0 XB1.0 ?.
    virtual bool RegisterStreamables(NiStream& stream);
};

#include "Gamebryo2.0/CORELIBS/NiMain/NiTriStripsDynamicData.inl"

#endif

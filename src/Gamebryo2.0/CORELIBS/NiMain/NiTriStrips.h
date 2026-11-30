// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiMain/NiTriStrips.h).
#ifndef GAMEBRYO_NITRISTRIPS_H
#define GAMEBRYO_NITRISTRIPS_H

#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DShader.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAVObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiDynamicEffectState.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiGeometryData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPropertyState.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSkinInstance.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriBasedGeom.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTStringMap.h"
#include "Gamebryo2.0/CORELIBS/NiMain/Win32/NiShader.h"

class NiTriStripsData;

// Type location src: OR PDB.
// CLASS NiTriStrips. Name src: EXE
class NiTriStrips : public NiTriBasedGeom
{
public:
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00719A40 XB1.2.1 0x8260DD48 PC1.2 0x008E5460 PC1.1 0x007313A0 PC1.0 0x007315B0 XB1.0 ?.
    static NiObject* CreateObject();
protected:
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiTriStrips() : NiTriBasedGeom() {}
public:
    // Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00719960 XB1.2.1 0x8260DC60 PC1.2 0x008E5380 PC1.1 0x007312D0 PC1.0 0x007314E0 XB1.0 ?.
    NiTriStrips(UInt16 usVertices, NiPoint3* pkVertex, NiPoint3* pkNormal,
        NiColorA* pkColor, NiPoint2* pkTexture, UInt16 usNumTextureSets,
        NiGeometryData::DataFlags eNBTMethod, UInt16 usTriangles, UInt16 usStrips,
        UInt16* pusStripLengths, UInt16* pusStripLists);
    // Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00719A20 XB1.2.1 0x8260DD08 PC1.2 0x008E5440 PC1.1 0x00731380 PC1.0 0x00731590 XB1.0 ?.
    NiTriStrips(NiTriStripsData* pkModelData);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x00719A10 XB1.2.1 ? PC1.2 0x008E5430 PC1.1 0x00731370 PC1.0 0x00731580 XB1.0 ?.
    NiDeclareRTTI;
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00719BE0 XB1.2.1 ? PC1.2 0x008E55D0 PC1.1 0x007314F0 PC1.0 0x00731700 XB1.0 ?.
    virtual NiObject* CreateClone(NiCloningProcess& kCloning);
    // Name src: EXE. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x00719C60 XB1.2.1 0x8260E030 PC1.2 0x008E5650 PC1.1 0x00731570 PC1.0 0x00731780 XB1.0 ?.
    virtual void GetViewerStrings(NiViewerStringsArray* pkStrings);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00719AF0 XB1.2.1 0x8260DE80 PC1.2 0x008E54E0 PC1.1 0x00731410 PC1.0 0x00731620 XB1.0 ?.
    virtual void GetModelTriangle(UInt16 usTriangle, NiPoint3*& pkP0,
        NiPoint3*& pkP1, NiPoint3*& pkP2);
    // Name src: Gamebryo 1.2.2.6. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x00719B60 XB1.2.1 0x8260DF10 PC1.2 0x008E5550 PC1.1 0x00731470 PC1.0 0x00731680 XB1.0 ?.
    virtual void RenderImmediate(NiRenderer* pkRenderer);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00719BA0 XB1.2.1 0x8260DFA0 PC1.2 0x008E5590 PC1.1 0x007314B0 PC1.0 0x007316C0 XB1.0 ?.
    virtual void OnlyRenderImmediate(NiRenderer* pkRenderer);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x00717620 XB1.2.1 ? PC1.2 F0x008E54D0 PC1.1 F0x007E5F50 PC1.0 F0x0072C080 XB1.0 ?.
    virtual void SaveBinary(NiStream& stream);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x00719AA0 XB1.2.1 ? PC1.2 F0x008E54C0 PC1.1 F0x007E5F20 PC1.0 F0x0072C050 XB1.0 ?.
    virtual void LoadBinary(NiStream& stream);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x00719AB0 XB1.2.1 ? PC1.2 F0x008E2F50 PC1.1 F0x007E5F30 PC1.0 F0x0072C060 XB1.0 ?.
    virtual void LinkObject(NiStream& stream);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x00719AC0 XB1.2.1 ? PC1.2 F0x008E2F60 PC1.1 F0x007E5F40 PC1.0 F0x0072C070 XB1.0 ?.
    virtual bool RegisterStreamables(NiStream& stream);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x007406F0 XB1.2.1 ? PC1.2 F0x008E2F70 PC1.1 F0x007E5F60 PC1.0 F0x0072C090 XB1.0 ?.
    virtual bool IsEqual(NiObject* object);
protected:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void CopyMembers(NiTriStrips* pkDest, NiCloningProcess& kCloning);
};

#endif

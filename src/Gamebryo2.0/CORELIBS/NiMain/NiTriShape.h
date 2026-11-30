// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiMain/NiTriShape.h).
#ifndef GAMEBRYO_NITRISHAPE_H
#define GAMEBRYO_NITRISHAPE_H

#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DShader.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAVObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiDynamicEffectState.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiGeometry.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiGeometryData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPropertyState.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSkinData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriBasedGeom.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTStringMap.h"
#include "Gamebryo2.0/CORELIBS/NiMain/Win32/NiShader.h"

class NiTriShapeData;

class NiPoint3;

class NiRenderer;

class NiCloningProcess;

class NiStream;

class NiObject;
class NiPoint2;
class NiColorA;

// Type location src: OR PDB.
// CLASS NiTriShape. Name src: EXE
class NiTriShape : public NiTriBasedGeom
{
public:
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x007175C0 XB1.2.1 0x8260B518 PC1.2 0x008E2EF0 PC1.1 0x0072BD30 PC1.0 0x0072BFF0 XB1.0 ?.
    static NiObject* CreateObject();
protected:
    // Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00717590 XB1.2.1 0x8260B4D0 PC1.2 0x008E2EC0 PC1.1 0x0072BD00 PC1.0 0x0072BFC0 XB1.0 ?.
    NiTriShape();
public:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    inline unsigned short* GetTriList() const;
    // Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00717570 XB1.2.1 0x8260B490 PC1.2 0x008E2EA0 PC1.1 0x0072BCE0 PC1.0 0x0072BFA0 XB1.0 ?.
    NiTriShape(NiTriShapeData* pkModelData);
    // Args src: OR PDB.
    // FUNCTION PC1.2.1 0x007174B0 XB1.2.1 0x8260B3F8 PC1.2 0x008E2DE0 PC1.1 0x0072BC30 PC1.0 0x0072BEF0 XB1.0 ?.
    NiTriShape(UInt16 usVertices, NiPoint3* pkVertex, NiPoint3* pkNormal, NiColorA* pkColor,
        NiPoint2* pkTexture, UInt16 usNumTextureSets, NiGeometryData::DataFlags eNBTMethod, UInt16 usTriangles, UInt16* pusTriList);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x00717560 XB1.2.1 ? PC1.2 0x008E2E90 PC1.1 0x0072BCD0 PC1.0 0x0072BF90 XB1.0 ?.
    NiDeclareRTTI;
    // Name & args & locals src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x00717710 XB1.2.1 ? PC1.2 0x008E3060 PC1.1 0x0072BE70 PC1.0 0x0072C180 XB1.0 ?.
    virtual NiObject* CreateClone(NiCloningProcess& kCloning);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00719AA0 XB1.2.1 0x8260DDB0 PC1.2 0x008E54C0 PC1.1 0x007E5F20 PC1.0 0x0072C050 XB1.0 ?.
    virtual void LoadBinary(NiStream& kStream);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00719AB0 XB1.2.1 0x8263B4C8 PC1.2 0x008E2F50 PC1.1 0x007E5F30 PC1.0 0x0072C060 XB1.0 ?.
    virtual void LinkObject(NiStream& kStream);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00719AC0 XB1.2.1 0x8260B580 PC1.2 0x008E2F60 PC1.1 0x007E5F40 PC1.0 0x0072C070 XB1.0 ?.
    virtual bool RegisterStreamables(NiStream& kStream);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00717620 XB1.2.1 0x8260B588 PC1.2 0x008E54D0 PC1.1 0x007E5F50 PC1.0 0x0072C080 XB1.0 ?.
    virtual void SaveBinary(NiStream& kStream);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x007406F0 XB1.2.1 0x8260DDB8 PC1.2 0x008E2F70 PC1.1 0x007E5F60 PC1.0 0x0072C090 XB1.0 ?.
    virtual bool IsEqual(NiObject* pObject);
    // Name src: EXE. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x00717790 XB1.2.1 0x8260B7A0 PC1.2 0x008E30E0 PC1.1 0x0072BEF0 PC1.0 0x0072C200 XB1.0 ?.
    virtual void GetViewerStrings(NiViewerStringsArray* pkStrings);
    // Name & args src: Gamebryo 1.2.2.6. Locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (NIASSERT -> assert; int -> short).
    // FUNCTION PC1.2.1 0x00717630 XB1.2.1 0x8260B5A0 PC1.2 0x008E2F80 PC1.1 0x0072BD90 PC1.0 0x0072C0A0 XB1.0 ?.
    virtual void GetModelTriangle(UInt16 usTriangle, NiPoint3*& pkP0,
        NiPoint3*& pkP1, NiPoint3*& pkP2);
    // Name src: Gamebryo 1.2.2.6. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x00717690 XB1.2.1 0x8260B680 PC1.2 0x008E2FE0 PC1.1 0x0072BDF0 PC1.0 0x0072C100 XB1.0 ?.
    virtual void RenderImmediate(NiRenderer* pkRenderer);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x007176D0 XB1.2.1 0x8260B710 PC1.2 0x008E3020 PC1.1 0x0072BE30 PC1.0 0x0072C140 XB1.0 ?.
    virtual void OnlyRenderImmediate(NiRenderer* pkRenderer);

protected:
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x007175B0 XB1.2.1 ? PC1.2 0x008E2EE0 PC1.1 0x0072BD20 PC1.0 0x0072BFE0 XB1.0 ?.
    void CopyMembers(
        NiTriShape* destination, NiCloningProcess& cloning);

public:
    // Name src: OR PDB. Body: Gamebryo 2.3 donor.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    unsigned int GetTriListLength() const;
};

#endif

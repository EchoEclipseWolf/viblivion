// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/BSScissorTriShape.h).
#ifndef TESSHARED_BSSCISSORTRISHAPE_H
#define TESSHARED_BSSCISSORTRISHAPE_H

#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DShader.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAVObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiDynamicEffectState.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiGeometry.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiGeometryData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPropertyState.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSkinData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriShape.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTStringMap.h"
#include "Gamebryo2.0/CORELIBS/NiMain/Win32/NiShader.h"

class NiGeometryData;

class NiStream;

class NiObject;

// Type location src: OR PDB.
// CLASS BSScissorTriShape. Name src: EXE
class BSScissorTriShape : public NiTriShape
{
    friend class InterfaceManager;
public:
    // FUNCTION PC1.2.1 0x004A1840 XB1.2.1 0x825F8EA0 PC1.2 0x004A16C0 PC1.1 0x00499CE0 PC1.0 0x00499D60 XB1.0 ?.
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x004A1830 XB1.2.1 0x821CFAC0 PC1.2 0x004A16B0 PC1.1 0x00499B40 PC1.0 0x00499BC0 XB1.0 ?.
    NiDeclareRTTI;
    // Name src: Gamebryo 1.2.2.6. Args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004A1870 XB1.2.1 0x825F8F00 PC1.2 0x004A16F0 PC1.1 0x00499D00 PC1.0 0x00499D80 XB1.0 ?.
    virtual NiObject* CreateClone(NiCloningProcess& cloning);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 F0x00719AA0 XB1.2.1 ? PC1.2 F0x008E54C0 PC1.1 F0x007E5F20 PC1.0 F0x0072C050 XB1.0 ?.
    virtual void LoadBinary(NiStream& stream);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 F0x00719AB0 XB1.2.1 ? PC1.2 F0x008E2F50 PC1.1 F0x007E5F30 PC1.0 F0x0072C060 XB1.0 ?.
    virtual void LinkObject(NiStream& stream);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 F0x00719AC0 XB1.2.1 ? PC1.2 F0x008E2F60 PC1.1 F0x007E5F40 PC1.0 F0x0072C070 XB1.0 ?.
    virtual bool RegisterStreamables(NiStream& stream);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 F0x00717620 XB1.2.1 ? PC1.2 F0x008E54D0 PC1.1 F0x007E5F50 PC1.0 F0x0072C080 XB1.0 ?.
    virtual void SaveBinary(NiStream& stream);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 F0x007406F0 XB1.2.1 ? PC1.2 F0x008E2F70 PC1.1 F0x007E5F60 PC1.0 F0x0072C090 XB1.0 ?.
    virtual bool IsEqual(NiObject* object);
    // Name src: EXE. Args src: OR PDB.
    // FUNCTION PC1.2.1 0x004A1820 XB1.2.1 ? PC1.2 0x004A16A0 PC1.1 0x00499C00 PC1.0 0x00499C80 XB1.0 ?.
    virtual void GetViewerStrings(NiViewerStringsArray* strings);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 F0x007226F0 XB1.2.1 ? PC1.2 F0x008EE010 PC1.1 F0x0072F550 PC1.0 F0x0072F800 XB1.0 ?.
    virtual void SetModelData(NiGeometryData* modelData);
    // Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
    // FUNCTION PC1.2.1 0x004A1920 XB1.2.1 0x821CF9D8 PC1.2 0x004A17A0 PC1.1 0x00499C10 PC1.0 0x00499C90 XB1.0 ?.
    virtual void RenderImmediate(NiRenderer* pkRenderer);
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 0x00499BC0 PC1.0 INLINEE XB1.0 ? BSScissorTriShape::~BSScissorTriShape.
    virtual ~BSScissorTriShape() {}
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    BSScissorTriShape();
    // Args src: OR PDB.
    // FUNCTION PC1.2.1 0x004A1780 XB1.2.1 ? PC1.2 0x004A1600 PC1.1 0x00499B50 PC1.0 0x00499BD0 XB1.0 ?.
    BSScissorTriShape(UInt16 usVertices, NiPoint3* pkVertex, NiPoint3* pkNormal, NiColorA* pkColor,
        NiPoint2* pkTexture, UInt16 usNumTextureSets, NiGeometryData::DataFlags eNBTMethod, UInt16 usTriangles, UInt16* pusTriList,
        SInt32 iLeft, SInt32 iTop, SInt32 iRight, SInt32 iBottom);

    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004A17F0 XB1.2.1 ? PC1.2 0x004A1670 PC1.1 0x00499BD0 PC1.0 0x00499C50 XB1.0 ?.
    void SetScissorRect(SInt32 aiLeft, SInt32 aiTop, SInt32 aiRight, SInt32 aiBottom);

protected:
    tagRECT kRect;                    // C0. Name src: OR PDB
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void CopyMembers(BSScissorTriShape* pDest, NiCloningProcess& arCloneData);
};

#endif

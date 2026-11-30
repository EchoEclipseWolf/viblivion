// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiMain/NiTriBasedGeom.h).
#ifndef GAMEBRYO_NITRIBASEDGEOM_H
#define GAMEBRYO_NITRIBASEDGEOM_H

#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DShader.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAVObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiDynamicEffectState.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiGeometry.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiGeometryData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPropertyState.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSkinInstance.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSmartPointer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTList.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriBasedGeomData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTStringMap.h"
#include "Gamebryo2.0/CORELIBS/NiMain/Win32/NiShader.h"

// Type location src: OR PDB.
// CLASS NiTriBasedGeom. Name src: EXE
class NiTriBasedGeom : public NiGeometry
{
protected:
    // Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x007226C0 XB1.2.1 0x82617B18 PC1.2 0x008EDFE0 PC1.1 0x007413A0 PC1.0 0x00741530 XB1.0 ?.
    NiTriBasedGeom();
    // Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00722690 XB1.2.1 0x82617AD8 PC1.2 0x008EDFB0 PC1.1 0x00741370 PC1.0 0x00741500 XB1.0 ?.
    NiTriBasedGeom(NiTriBasedGeomData* pkModelData);
public:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x007226B0 XB1.2.1 0x82617B70 PC1.2 0x008EDFD0 PC1.1 0x00741390 PC1.0 0x00741520 XB1.0 ?.
    NiDeclareRTTI;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x007616D0 XB1.2.1 ? PC1.2 F0x008FB380 PC1.1 F0x00499B30 PC1.0 F0x004CD130 XB1.0 ?.
    virtual NiTriBasedGeom* IsTriBasedGeom() { return this; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    inline unsigned short GetTriangleCount() const;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    inline void SetActiveTriangleCount(unsigned short usActive);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    inline unsigned short GetActiveTriangleCount() const;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    inline void GetTriangleIndices(unsigned short i, unsigned short& i0,
        unsigned short& i1, unsigned short& i2) const;
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x007178F0 XB1.2.1 ? PC1.2 F0x008E3240 PC1.1 F0x00771700 PC1.0 F0x0072C350 XB1.0 ?.
    virtual void LoadBinary(NiStream& stream);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x00717900 XB1.2.1 ? PC1.2 F0x008E3250 PC1.1 F0x00771710 PC1.0 F0x0072C360 XB1.0 ?.
    virtual void LinkObject(NiStream& kStream);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x00717910 XB1.2.1 ? PC1.2 F0x008FB410 PC1.1 F0x00771720 PC1.0 F0x0072C370 XB1.0 ?.
    virtual bool RegisterStreamables(NiStream& kStream);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x00717920 XB1.2.1 ? PC1.2 F0x008EE030 PC1.1 F0x00771730 PC1.0 F0x0072C380 XB1.0 ?.
    virtual void SaveBinary(NiStream& kStream);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x00722710 XB1.2.1 ? PC1.2 F0x008FB420 PC1.1 F0x00771740 PC1.0 F0x0072C390 XB1.0 ?.
    virtual bool IsEqual(NiObject* pkObject);
    // Name src: EXE. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x00722750 XB1.2.1 0x82617BE0 PC1.2 0x008EE070 PC1.1 0x007413F0 PC1.0 0x00741580 XB1.0 ?.
    virtual void GetViewerStrings(NiViewerStringsArray* pkStrings);
    virtual void GetModelTriangle(UInt16 usTriangle, NiPoint3*& pkP0,
        NiPoint3*& pkP1, NiPoint3*& pkP2) = 0;

    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x007226E0 XB1.2.1 ? PC1.2 0x008EE000 PC1.1 0x007DF530 PC1.0 0x00499C40 XB1.0 ?.
    virtual ~NiTriBasedGeom();

protected:
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00722700 XB1.2.1 ? PC1.2 0x008EE020 PC1.1 F0x00771690 PC1.0 F0x007718F0 XB1.0 ?.
    void CopyMembers(NiTriBasedGeom* destination, NiCloningProcess& cloning);
public:
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x007226F0 XB1.2.1 0x826400B0 PC1.2 0x008EE010 PC1.1 0x0072F550 PC1.0 0x0072F800 XB1.0 ?.
    virtual void SetModelData(NiGeometryData* pkModelData);
};

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline unsigned short NiTriBasedGeom::GetTriangleCount() const
{
    NiTriBasedGeomData* pkData =
        static_cast<NiTriBasedGeomData*>((NiGeometryData*)m_spModelData);
    return pkData->GetTriangleCount();
}
// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiTriBasedGeom::SetActiveTriangleCount(unsigned short usActive)
{
    ((NiTriBasedGeomData*) GetModelData())->
        SetActiveTriangleCount(usActive);
}
// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline unsigned short NiTriBasedGeom::GetActiveTriangleCount() const
{
    return ((NiTriBasedGeomData*) GetModelData())->
        GetActiveTriangleCount();
}
// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiTriBasedGeom::GetTriangleIndices(unsigned short i,
    unsigned short& i0, unsigned short& i1, unsigned short& i2) const
{
    ((NiTriBasedGeomData*) GetModelData())->
        GetTriangleIndices(i, i0, i1, i2);
}

#endif

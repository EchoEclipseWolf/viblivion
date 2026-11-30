// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiMain/NiScreenElements.h).
#ifndef GAMEBRYO_NISCREENELEMENTS_H
#define GAMEBRYO_NISCREENELEMENTS_H

#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DShader.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAVObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiDynamicEffectState.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiGeometry.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiGeometryData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPropertyState.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiScreenElementsData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSkinData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriShape.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTStringMap.h"
#include "Gamebryo2.0/CORELIBS/NiMain/Win32/NiShader.h"

class NiCloningProcess;

class NiStream;

class NiObject;

class NiScreenElementsData;

// Type location src: OR PDB.
// CLASS NiScreenElements. Name src: EXE
class NiScreenElements : public NiTriShape
{
public:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x00709C70 XB1.2.1 ? PC1.2 0x008D5400 PC1.1 0x007002B0 PC1.0 0x00700500 XB1.0 ?.
    static NiObject* CreateObject();
protected:
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiScreenElements();
public:
    // Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x00709D10 XB1.2.1 0x825F8E60 PC1.2 0x008D5460 PC1.1 0x00700310 PC1.0 0x00700570 XB1.0 ?.
    explicit NiScreenElements(NiScreenElementsData* pkModelData);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x00709C50 XB1.2.1 ? PC1.2 0x008D53E0 PC1.1 0x00700280 PC1.0 0x007004D0 XB1.0 ?.
    NiDeclareRTTI;
    // Name & args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x00709C60 XB1.2.1 0x825F8DB8 PC1.2 0x008D53F0 PC1.1 0x007002A0 PC1.0 0x007004F0 XB1.0 ?.
    void Draw(NiRenderer* pkRenderer);
    // Name src: Gamebryo 1.2.2.6. Args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00709D60 XB1.2.1 ? PC1.2 0x008D54B0 PC1.1 0x00700350 PC1.0 0x007005B0 XB1.0 ?.
    virtual NiObject* CreateClone(NiCloningProcess& kCloning);
    // Name src: Gamebryo 1.2.2.6. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x00709CD0 XB1.2.1 ? PC1.2 0x008FB870 PC1.1 0x007DF5A0 PC1.0 0x00700560 XB1.0 ?.
    virtual void LoadBinary(NiStream& stream);
    // Name src: Gamebryo 1.2.2.6. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x00709CE0 XB1.2.1 ? PC1.2 0x008FB880 PC1.1 0x007DF5B0 PC1.0 0x007DF4E0 XB1.0 ?.
    virtual void LinkObject(NiStream& stream);
    // Name src: Gamebryo 1.2.2.6. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x00709CF0 XB1.2.1 ? PC1.2 0x008FB890 PC1.1 0x007DF5C0 PC1.0 0x007DF4F0 XB1.0 ?.
    virtual bool RegisterStreamables(NiStream& stream);
    // Name src: Gamebryo 1.2.2.6. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x00738890 XB1.2.1 ? PC1.2 0x008FB8A0 PC1.1 0x007DF5D0 PC1.0 0x007DF500 XB1.0 ?.
    virtual void SaveBinary(NiStream& stream);
    // Name src: Gamebryo 1.2.2.6. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x00709D00 XB1.2.1 ? PC1.2 0x008FB8B0 PC1.1 0x007DF5E0 PC1.0 0x007DF510 XB1.0 ?.
    virtual bool IsEqual(NiObject* object);
    // Name src: EXE. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x00709DE0 XB1.2.1 0x825F8F60 PC1.2 0x008D5530 PC1.1 0x007003D0 PC1.0 0x00700630 XB1.0 ?.
    virtual void GetViewerStrings(NiViewerStringsArray* pkStrings);
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 0x00700290 PC1.0 0x007004E0 XB1.0 ?.
    virtual ~NiScreenElements() {}

protected:
    // Name src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiScreenElementsData* Data() { return (NiScreenElementsData*)GetModelData(); }
public:
    // Name src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    int Insert(UInt16 usNumVertices, UInt16 usNumTriangles = 0, const UInt16* ausTriList = 0)
        { return Data()->Insert(usNumVertices, usNumTriangles, ausTriList); }
    // Name src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool SetRectangle(int iPolygon, float fLeft, float fTop, float fWidth, float fHeight)
        { return Data()->SetRectangle(iPolygon, fLeft, fTop, fWidth, fHeight); }
    // Name src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool SetTextures(int iPolygon, UInt16 usSet, float fLeft, float fTop, float fRight, float fBottom)
        { return Data()->SetTextures(iPolygon, usSet, fLeft, fTop, fRight, fBottom); }
    // Name src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void UpdateBound() { Data()->UpdateBound(); }

protected:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void CopyMembers(NiScreenElements* destination,
        NiCloningProcess& cloning);

public:
    // Name src: OR PDB. Body: Gamebryo 2.3 donor.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetPGrowBy(int iPGrowBy);

    // Name src: OR PDB. Body: Gamebryo 2.3 donor.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetTGrowBy(int iTGrowBy);

    // Name src: OR PDB. Body: Gamebryo 2.3 donor.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetVGrowBy(int iVGrowBy);
};

// Type location src: OR PDB.
// CLASS NiScreenGeometry. Name src: EXE
class NiScreenGeometry : public NiTriShape
{
public:
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00738830 XB1.2.1 0x82633FD8 PC1.2 0x008FB810 PC1.1 0x007DF540 PC1.0 0x007DF480 XB1.0 ?.
    static NiObject* CreateObject();
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x00738820 XB1.2.1 ? PC1.2 0x008FB800 PC1.1 0x007DF520 PC1.0 0x007DF460 XB1.0 ?.
    NiDeclareRTTI;
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00738D40 XB1.2.1 ? PC1.2 F0x008D54B0 PC1.1 0x007DFAD0 PC1.0 0x007DFA00 XB1.0 ?.
    virtual NiObject* CreateClone(NiCloningProcess& kCloning);
    // Name src: EXE. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x0073A730 XB1.2.1 0x826354F8 PC1.2 F0x008D5530 PC1.1 0x007E1570 PC1.0 0x007E14A0 XB1.0 ?.
    virtual void GetViewerStrings(NiViewerStringsArray* pkStrings);
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiScreenGeometry() {}
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 0x007DF470 XB1.0 ?.
    virtual ~NiScreenGeometry() {}

protected:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void CopyMembers(NiScreenGeometry* destination,
        NiCloningProcess& cloning);
public:
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x00709CE0 XB1.2.1 ? PC1.2 F0x008FB880 PC1.1 F0x007DF5B0 PC1.0 F0x007DF4E0 XB1.0 ?.
    virtual void LinkObject(NiStream& stream);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x00709CF0 XB1.2.1 ? PC1.2 F0x008FB890 PC1.1 F0x007DF5C0 PC1.0 F0x007DF4F0 XB1.0 ?.
    virtual bool RegisterStreamables(NiStream& stream);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x00738890 XB1.2.1 ? PC1.2 F0x008FB8A0 PC1.1 F0x007DF5D0 PC1.0 F0x007DF500 XB1.0 ?.
    virtual void SaveBinary(NiStream& stream);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x00709CD0 XB1.2.1 ? PC1.2 F0x008FB870 PC1.1 F0x007DF5A0 PC1.0 F0x00700560 XB1.0 ?.
    virtual void LoadBinary(NiStream& stream);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x00709D00 XB1.2.1 ? PC1.2 F0x008FB8B0 PC1.1 F0x007DF5E0 PC1.0 F0x007DF510 XB1.0 ?.
    virtual bool IsEqual(NiObject* object);
};

// Name src: OR PDB. Body: Gamebryo 2.3 donor.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiScreenElements::SetPGrowBy(int iPGrowBy)
{
    Data()->SetPGrowBy(iPGrowBy);
}

// Name src: OR PDB. Body: Gamebryo 2.3 donor.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiScreenElements::SetTGrowBy(int iTGrowBy)
{
    Data()->SetTGrowBy(iTGrowBy);
}

// Name src: OR PDB. Body: Gamebryo 2.3 donor.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiScreenElements::SetVGrowBy(int iVGrowBy)
{
    Data()->SetVGrowBy(iVGrowBy);
}

#endif

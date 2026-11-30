// File src: OR PDB (W:/Altar/Oblivion/Sources/BSHavok/bhkPlaneShape.h).
#ifndef BSHAVOK_BHKPLANESHAPE_H
#define BSHAVOK_BHKPLANESHAPE_H

#include "BSHavok/bhkHeightFieldShape.h"
#include "BSHavok/bhkSphereRepShape.h"
#include "BSHavok/bhkConvert.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStream.h"
#include "SDK/BSMemory/AlignedNew16.h"
#include "Types.h"

// Height field shape part of the plane cinfo; its constructor clears the first dword before the vectors.
// Type location src: inferred.
// CLASS hkHeightFieldShapeCinfo. Name src: OR PDB
struct hkHeightFieldShapeCinfo : public hkShapeCinfo
{
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    hkHeightFieldShapeCinfo() {}
};

// Construction info of the plane shape.
// Type location src: FNV PDB.
// CLASS hkPlaneShapeCinfo. Name src: OR PDB
struct hkPlaneShapeCinfo : public hkHeightFieldShapeCinfo
{
    NEW_DELETE_ALIGNED16

    bhkVector4 m_plane;            // 10. Name src: OR PDB
    bhkVector4 m_aabbHalfExtents;       // 20. Name src: OR PDB
    bhkVector4 m_aabbCenter;       // 30. Name src: OR PDB
};

// CLASS bhkPlaneShape. Name src: EXE
class ahkPlaneShape;

// Type location src: OR PDB.
class bhkPlaneShape : public bhkHeightFieldShape
{
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    ahkPlaneShape* operator*() { return this ? (ahkPlaneShape*)phkObject : 0; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    inline void GetPlane(hkVector4& arPlane);
    // Size of the construction info read by LoadCInfo.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x00532D70 XB1.2.1 ? PC1.2 F0x005329D0 PC1.1 F0x006821A0 PC1.0 F0x00799030 XB1.0 ?.
    virtual UInt32 QCinfoSize() { return 0x40; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x008C41B0 XB1.2.1 0x827D73A8 PC1.2 0x0071C470 PC1.1 0x00795320 PC1.0 0x00795510 XB1.0 ?.
    NiDeclareRTTI;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x008C4210 XB1.2.1 0x827D7598 PC1.2 0x0071C4D0 PC1.1 0x007953A0 PC1.0 0x00795590 XB1.0 ?.
    static NiObject* CreateObject();
    // Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
    // FUNCTION PC1.2.1 F0x008AEAB0 XB1.2.1 0x827D6E90 PC1.2 F0x00706E70 PC1.1 0x007955B0 PC1.0 F0x00756460 XB1.0 ?.
    virtual void LoadBinary(NiStream& stream);
    // Name src: EXE. Args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x008C46A0 XB1.2.1 0x827D7B00 PC1.2 0x0071C960 PC1.1 0x00795770 PC1.0 0x00795950 XB1.0 ?.
    virtual void GetViewerStrings(NiViewerStringsArray* apStrings);
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bhkPlaneShape() { ++iCount; }
    // Name src: Gamebryo 1.2.2.6. Args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x008C42C0 XB1.2.1 0x827D7610 PC1.2 0x0071C580 PC1.1 0x00795430 PC1.0 0x00795620 XB1.0 ?.
    virtual NiObject* CreateClone(NiCloningProcess& arCloneData);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x008C4610 XB1.2.1 0x827D7A28 PC1.2 0x0071C8D0 PC1.1 0x007956F0 PC1.0 0x007958D0 XB1.0 ?.
    virtual hkSerializableCinfo* CreateCinfo(bool& arCreated);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x008C4480 XB1.2.1 0x827D78C8 PC1.2 0x0071C740 PC1.1 0x007955E0 PC1.0 0x007957C0 XB1.0 ?.
    virtual void Init(hkSerializableCinfo* arInfo);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x008C43B0 XB1.2.1 0x827D76D0 PC1.2 0x0071C670 PC1.1 0x00795510 PC1.0 0x00795700 XB1.0 ?.
    virtual void CopyMembers(bhkSerializable* apDest, NiCloningProcess& arCloneData);
    // FUNCTION PC1.2.1 0x008C4450 XB1.2.1 0x827D73B8 PC1.2 0x0071C710 PC1.1 0x007955C0 PC1.0 0x007957A0 XB1.0 ?.
    virtual inline ~bhkPlaneShape();

    // Fills a cinfo from the wrapped shape.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x008C41C0 XB1.2.1 ? PC1.2 0x0071C480 PC1.1 0x00795350 PC1.0 0x00795540 XB1.0 ?.
    void GetCinfo(hkPlaneShapeCinfo& arInfo);

    // GLOBAL PC1.2.1 0x00BA810C XB1.2.1 ? PC1.2 0x00B9CB0C PC1.1 0x00B65738 PC1.0 0x00B4BAC0 XB1.0 ?. Name src: OR PDB
    static SInt32 iCount;
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x008BD910 XB1.2.1 ? PC1.2 F0x00716DA0 PC1.1 F0x0078F770 PC1.0 F0x0078FF90 XB1.0 ?.
    virtual void KillCinfo(bool abCreated);
};

#endif

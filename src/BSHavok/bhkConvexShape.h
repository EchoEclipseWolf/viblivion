// File src: OR PDB (W:/Altar/Oblivion/Sources/BSHavok/bhkConvexShape.h).
#ifndef BSHAVOK_BHKCONVEXSHAPE_H
#define BSHAVOK_BHKCONVEXSHAPE_H

#include "BSHavok/bhkSphereRepShape.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStream.h"
#include <hkcollide/shape/Convex/hkConvexShape.h>
#include "Types.h"

template <class T> class NiTArray;
typedef NiTArray<char*> NiViewerStringsArray;

// Type location src: OR PDB.
// CLASS bhkConvexShape. Name src: EXE
class bhkConvexShape : public bhkSphereRepShape
{
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    hkConvexShape* operator*() { return (hkConvexShape*)phkObject; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    inline float GetRadius();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    inline void SetRadius(float afRadius);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x00531E50 XB1.2.1 0x82285E58 PC1.2 0x00531AA0 PC1.1 0x005267F0 PC1.0 0x00526D20 XB1.0 ?.
    NiDeclareRTTI;
    // Name src: EXE. Args src: OR PDB.
    // FUNCTION PC1.2.1 0x008AEAC0 XB1.2.1 0x827B7578 PC1.2 0x00706E80 PC1.1 0x007564C0 PC1.0 0x00756470 XB1.0 ?.
    virtual void GetViewerStrings(NiViewerStringsArray* apStrings);
    // Name src: Gamebryo 2.0. Args src: OR PDB.
    // FUNCTION PC1.2.1 0x008AEAB0 XB1.2.1 ? PC1.2 0x00706E70 PC1.1 F0x007955B0 PC1.0 0x00756460 XB1.0 ?.
    virtual void LoadBinary(NiStream& arStream);
    // Name src: Gamebryo 2.0.
    // FUNCTION PC1.2.1 F0x008A2600 XB1.2.1 ? PC1.2 F0x006FAA50 PC1.1 F0x007345E0 PC1.0 F0x00734790 XB1.0 ?.
    virtual void LinkObject(NiStream& arStream);
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bhkConvexShape() { ++iCount; }
    // FUNCTION PC1.2.1 0x008AE9F0 XB1.2.1 0x827B7470 PC1.2 0x00706DB0 PC1.1 0x00756420 PC1.0 0x007563C0 XB1.0 ?.
    virtual ~bhkConvexShape();

    // Copies the wrapped sphere radius into a cinfo.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x008AEA60 XB1.2.1 0x827B74C0 PC1.2 0x00706E20 PC1.1 0x00756480 PC1.0 0x00756420 XB1.0 ?.
    void GetCinfo(hkConvexShapeCinfo& arInfo);

    // GLOBAL PC1.2.1 0x00BA7F50 XB1.2.1 ? PC1.2 0x00B9C950 PC1.1 0x00B63440 PC1.0 0x00B497C0 XB1.0 ?. Name src: OR PDB
    static UInt32 iCount;
};

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline float bhkConvexShape::GetRadius()
{
    return (this && phkObject) ? (**this)->getRadius() : hkConvexShapeCinfo::fDefaultRadius;
}

#endif

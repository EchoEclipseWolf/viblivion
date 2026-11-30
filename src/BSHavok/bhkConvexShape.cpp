// File src: OR PDB (W:/Altar/Oblivion/Sources/BSHavok/bhkConvexShape.cpp).
#include "BSHavok/bhkConvexShape.h"
#include "Gamebryo2.0/CORELIBS/NiSystem/NiEndian.h"
#include "BSHavok/bhkConvert.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiViewerStrings.h"
#include <hkcollide/shape/Convex/hkConvexShape.h>

// GLOBAL PC1.2.1 0x00B2EFC4 XB1.2.1 0x82A5159C PC1.2 0x00B24DDC PC1.1 0x00AE68D4 PC1.0 0x00AD12C4 XB1.0 ?. Name src: OR PDB
float hkConvexShapeCinfo::fDefaultRadius = 0.1f;

// FUNCTION PC1.2.1 0x00531E60 XB1.2.1 0x82285EC8 PC1.2 0x00531AB0 PC1.1 0x00526800 PC1.0 0x00526D30 XB1.0 ?.

// INIT PC1.2.1 0x00A12440 XB1.2.1 ? PC1.2 0x00A005C0 PC1.1 0x009DDB00 PC1.0 0x009CC4B0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00BA7F54 XB1.2.1 0x82AEC400 PC1.2 0x00B9C954 PC1.1 0x00B63444 PC1.0 0x00B497C4 XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(bhkConvexShape, bhkSphereRepShape);

// GLOBAL PC1.2.1 0x00BA7F50 XB1.2.1 ? PC1.2 0x00B9C950 PC1.1 0x00B63440 PC1.0 0x00B497C0 XB1.0 ?. Name src: OR PDB
UInt32 bhkConvexShape::iCount;

// FUNCTION PC1.2.1 0x008AE9F0 XB1.2.1 0x827B7470 PC1.2 0x00706DB0 PC1.1 0x00756420 PC1.0 0x007563C0 XB1.0 ?.
bhkConvexShape::~bhkConvexShape()
{
    bhkSerializable::Kill();
    --iCount;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x008AEA60 XB1.2.1 0x827B74C0 PC1.2 0x00706E20 PC1.1 0x00756480 PC1.0 0x00756420 XB1.0 ?.
void bhkConvexShape::GetCinfo(hkConvexShapeCinfo& arInfo)
{
    bhkShape::GetCinfo(arInfo);
    arInfo.m_radius = GetRadius();
}

// Name src: Gamebryo 2.0. Args src: OR PDB.
// FUNCTION PC1.2.1 0x008AEAB0 XB1.2.1 ? PC1.2 0x00706E70 PC1.1 F0x007955B0 PC1.0 0x00756460 XB1.0 ?.
void bhkConvexShape::LoadBinary(NiStream& arStream)
{
    bhkSphereRepShape::LoadBinary(arStream);
#ifdef XENON
    // Xbox 360 only: the cinfo is read little-endian and swapped in place.
    bool bCreated;
    hkConvexShapeCinfo* pkInfo = (hkConvexShapeCinfo*)CreateCinfo(bCreated);
    if (pkInfo)
    {
        NiEndian::Swap32((char*)&pkInfo->m_radius, 1);
    }
#endif
}

// Name src: EXE. Args src: OR PDB.
// FUNCTION PC1.2.1 0x008AEAC0 XB1.2.1 0x827B7578 PC1.2 0x00706E80 PC1.1 0x007564C0 PC1.0 0x00756470 XB1.0 ?.
void bhkConvexShape::GetViewerStrings(NiViewerStringsArray* apStrings)
{
    bhkSphereRepShape::GetViewerStrings(apStrings);
    apStrings->Add(NiGetViewerString(ms_RTTI.GetName()));
    float fRadius = GetRadius();
    fRadius = HK2NI(fRadius);
    apStrings->Add(NiGetViewerString("Radius", fRadius));
}

// Name src: Gamebryo 2.0.
// FUNCTION PC1.2.1 F0x008A2600 XB1.2.1 ? PC1.2 F0x006FAA50 PC1.1 F0x007345E0 PC1.0 F0x00734790 XB1.0 ?.
void bhkConvexShape::LinkObject(NiStream& kStream)
{
    bhkSphereRepShape::LinkObject(kStream);
}

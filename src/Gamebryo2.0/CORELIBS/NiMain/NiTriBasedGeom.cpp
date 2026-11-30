// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiMain/NiTriBasedGeom.cpp).
#include "Gamebryo2.0/CORELIBS/NiMain/NiGeometry.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiGeometryData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriBasedGeom.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiViewerStrings.h"

// INIT PC1.2.1 0x00A0A000 XB1.2.1 ? PC1.2 0x00A06010 PC1.1 0x009DD6E0 PC1.0 0x009CC090 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3FD54 XB1.2.1 0x82A8557C PC1.2 0x00BA4C54 PC1.1 0x00B63038 PC1.0 0x00B493B8 XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(NiTriBasedGeom, NiGeometry);

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x007226E0 XB1.2.1 ? PC1.2 0x008EE000 PC1.1 0x007DF530 PC1.0 0x00499C40 XB1.0 ?.
NiTriBasedGeom::~NiTriBasedGeom()
{
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x007226F0 XB1.2.1 0x826400B0 PC1.2 0x008EE010 PC1.1 0x0072F550 PC1.0 0x0072F800 XB1.0 ?.
void NiTriBasedGeom::SetModelData(NiGeometryData* pkModelData)
{
    NiGeometry::SetModelData(pkModelData);
}

// Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x007226C0 XB1.2.1 0x82617B18 PC1.2 0x008EDFE0 PC1.1 0x007413A0 PC1.0 0x00741530 XB1.0 ?.
NiTriBasedGeom::NiTriBasedGeom()
{
    /* */
}

// Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00722690 XB1.2.1 0x82617AD8 PC1.2 0x008EDFB0 PC1.1 0x00741370 PC1.0 0x00741500 XB1.0 ?.
NiTriBasedGeom::NiTriBasedGeom(NiTriBasedGeomData* pkModelData) : NiGeometry(pkModelData)
{
    /* */   
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00722700 XB1.2.1 ? PC1.2 0x008EE020 PC1.1 F0x00771690 PC1.0 F0x007718F0 XB1.0 ?.
void NiTriBasedGeom::CopyMembers(NiTriBasedGeom* pkDest, NiCloningProcess& kCloning)
{
    NiGeometry::CopyMembers(pkDest, kCloning);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x007178F0 XB1.2.1 ? PC1.2 F0x008E3240 PC1.1 F0x00771700 PC1.0 F0x0072C350 XB1.0 ?.
void NiTriBasedGeom::LoadBinary(NiStream& kStream)
{
    NiGeometry::LoadBinary(kStream);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x00717900 XB1.2.1 ? PC1.2 F0x008E3250 PC1.1 F0x00771710 PC1.0 F0x0072C360 XB1.0 ?.
void NiTriBasedGeom::LinkObject(NiStream& kStream)
{
    NiGeometry::LinkObject(kStream);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x00717910 XB1.2.1 ? PC1.2 F0x008FB410 PC1.1 F0x00771720 PC1.0 F0x0072C370 XB1.0 ?.
bool NiTriBasedGeom::RegisterStreamables(NiStream& kStream)
{
    return NiGeometry::RegisterStreamables(kStream);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x00717920 XB1.2.1 ? PC1.2 F0x008EE030 PC1.1 F0x00771730 PC1.0 F0x0072C380 XB1.0 ?.
void NiTriBasedGeom::SaveBinary(NiStream& kStream)
{
    NiGeometry::SaveBinary(kStream);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x00722710 XB1.2.1 ? PC1.2 F0x008FB420 PC1.1 F0x00771740 PC1.0 F0x0072C390 XB1.0 ?.
bool NiTriBasedGeom::IsEqual(NiObject* pkObject)
{
    return NiGeometry::IsEqual(pkObject);
}

// Name src: EXE. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x00722750 XB1.2.1 0x82617BE0 PC1.2 0x008EE070 PC1.1 0x007413F0 PC1.0 0x00741580 XB1.0 ?.
void NiTriBasedGeom::GetViewerStrings(NiViewerStringsArray* pkStrings)
{
    NiGeometry::GetViewerStrings(pkStrings);

    pkStrings->Add(NiGetViewerString(NiTriBasedGeom::ms_RTTI.GetName()));
}

// 1.0/1.1 copies of inline and template functions this file compiled, kept unfolded.
// FUNCTION PC1.2.1 - XB1.2.1 ? PC1.2 - PC1.1 0x007413C0 PC1.0 0x00741550 XB1.0 ?.

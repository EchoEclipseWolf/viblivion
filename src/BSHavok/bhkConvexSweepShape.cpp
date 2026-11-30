// File src: OR PDB (W:/Altar/Oblivion/Sources/BSHavok/bhkConvexSweepShape.cpp).
#include "BSHavok/bhkConvexShape.h"
#include "BSHavok/bhkConvexSweepShape.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStream.h"

// INIT PC1.2.1 0x00A12A10 XB1.2.1 ? PC1.2 0x00A00B90 PC1.1 0x009E46A0 PC1.0 0x009D3070 XB1.0 ?.
// GLOBAL PC1.2.1 0x00BA8164 XB1.2.1 0x82AEC650 PC1.2 0x00B9CB64 PC1.1 0x00B65790 PC1.0 0x00B4BB18 XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(bhkConvexSweepShape, bhkConvexShape);

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x008C9C80 XB1.2.1 0x827DDE68 PC1.2 0x00721F60 PC1.1 0x0079A910 PC1.0 0x0079AB50 XB1.0 ?.
NiObject* bhkConvexSweepShape::CreateObject()
{
    return new bhkConvexSweepShape;
}

// FUNCTION PC1.2.1 0x008C9E00 XB1.2.1 0x827DDE00 PC1.2 0x007220E0 PC1.1 0x0079AA70 PC1.0 0x0079ACE0 XB1.0 ?.

// Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
// FUNCTION PC1.2.1 0x008C9DF0 XB1.2.1 0x827DDDE8 PC1.2 0x007220D0 PC1.1 0x0079AA60 PC1.0 0x0079ACD0 XB1.0 ?.
void bhkConvexSweepShape::LinkObject(NiStream& arStream)
{
    bhkConvexShape::LinkObject(arStream);
}

// FUNCTION PC1.2.1 0x008C9C20 XB1.2.1 0x8261B2E8 PC1.2 0x00721F00 PC1.1 0x0079A8C0 PC1.0 0x0079AB00 XB1.0 ?.
bhkConvexSweepShape::~bhkConvexSweepShape()
{
    bhkSerializable::Kill();
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x008C9D30 XB1.2.1 0x827DDEE8 PC1.2 0x00722010 PC1.1 0x0079A9B0 PC1.0 0x0079ABF0 XB1.0 ?.
hkSerializableCinfo* bhkConvexSweepShape::CreateCinfo(bool& arCreated)
{
    if (!pInfo)
    {
        pInfo = new hkConvexSweepShapeCinfo;
        arCreated = true;
        return (hkSerializableCinfo*)pInfo;
    }
    arCreated = false;
    return (hkSerializableCinfo*)pInfo;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 F0x008B6950 XB1.2.1 ? PC1.2 F0x00707970 PC1.1 F0x00757FB0 PC1.0 0x0079AC60 XB1.0 ?.
void bhkConvexSweepShape::KillCinfo(bool abCreated)
{
    if (abCreated)
    {
        operator delete(pInfo);
        pInfo = 0;
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x008C9DB0 XB1.2.1 0x827DDD88 PC1.2 0x00722090 PC1.1 0x0079AA20 PC1.0 0x0079AC90 XB1.0 ?.
void bhkConvexSweepShape::Init(hkSerializableCinfo* apInfo)
{
    PostInit(apInfo);
}

// Name src: Gamebryo 1.2.2.6. Args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x008C9DC0 XB1.2.1 0x827DDD98 PC1.2 0x007220A0 PC1.1 0x0079AA30 PC1.0 0x0079ACA0 XB1.0 ?.
void bhkConvexSweepShape::LoadBinary(NiStream& arStream)
{
    NiObject* pobj = arStream.ResolveLinkID();
    bhkConvexShape::LoadBinary(arStream);
    arStream.ChangeObject(pobj);
}

// Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
// FUNCTION PC1.2.1 F0x006FDFF0 XB1.2.1 ? PC1.2 F0x00986350 PC1.1 F0x00905740 PC1.0 F0x00905580 XB1.0 ?.
bool bhkConvexSweepShape::RegisterStreamables(NiStream& arStream)
{
    return true;
}

// Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
// FUNCTION PC1.2.1 F0x0068F970 XB1.2.1 ? PC1.2 F0x0060CEB0 PC1.1 F0x004C06E0 PC1.0 F0x00465800 XB1.0 ?.
void bhkConvexSweepShape::SaveBinary(NiStream& arStream)
{
}

// Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
// FUNCTION PC1.2.1 F0x006FDFF0 XB1.2.1 ? PC1.2 F0x00986350 PC1.1 F0x00905740 PC1.0 F0x00905580 XB1.0 ?.
bool bhkConvexSweepShape::IsEqual(NiObject* apObject)
{
    return true;
}

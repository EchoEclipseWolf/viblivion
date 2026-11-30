// File src: OR PDB (W:/Altar/Oblivion/Sources/BSHavok/bhkConvexSweepShape.h).
#ifndef BSHAVOK_BHKCONVEXSWEEPSHAPE_H
#define BSHAVOK_BHKCONVEXSWEEPSHAPE_H

#include "BSHavok/bhkConvexShape.h"
#include "BSHavok/bhkSphereRepShape.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStream.h"
#include "Types.h"

// Cinfo of a convex sweep shape: the sphere-rep part plus two tuning values.
// Type location src: FNV PDB.
// CLASS hkConvexSweepShapeCinfo. Name src: OR PDB
struct hkConvexSweepShapeCinfo : public hkConvexShapeCinfo
{
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    inline hkConvexSweepShapeCinfo() : m_childShape(0), m_maxLinearVelocity(20.0f), m_linearVelocityClipDiff(5.0f) {}

    const hkConvexShape* m_childShape;  // 08. Name src: OR PDB
    float m_maxLinearVelocity;          // 0C. Name src: OR PDB
    float m_linearVelocityClipDiff;     // 10. Name src: OR PDB
};

// Type location src: OR PDB.
// CLASS bhkConvexSweepShape. Name src: EXE
class bhkConvexSweepShape : public bhkConvexShape
{
public:
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x008B6950 XB1.2.1 ? PC1.2 F0x00707970 PC1.1 F0x00757FB0 PC1.0 0x0079AC60 XB1.0 ?.
    virtual void KillCinfo(bool abCreated);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bhkConvexSweepShape() {}
    // Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
    // FUNCTION PC1.2.1 F0x006FDFF0 XB1.2.1 ? PC1.2 F0x00986350 PC1.1 F0x00905740 PC1.0 F0x00905580 XB1.0 ?.
    virtual bool IsEqual(NiObject* object);
    // Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
    // FUNCTION PC1.2.1 F0x006FDFF0 XB1.2.1 ? PC1.2 F0x00986350 PC1.1 F0x00905740 PC1.0 F0x00905580 XB1.0 ?.
    virtual bool RegisterStreamables(NiStream& stream);
    // Size of the construction info read by LoadCInfo.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x008C16C0 XB1.2.1 ? PC1.2 F0x007199D0 PC1.1 F0x0052E3F0 PC1.0 F0x0052E980 XB1.0 ?.
    virtual UInt32 QCinfoSize() { return 0x14; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x008C9C10 XB1.2.1 0x827DDDF0 PC1.2 0x00721EF0 PC1.1 0x0079A8B0 PC1.0 0x0079AAF0 XB1.0 ?.
    NiDeclareRTTI;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x008C9C80 XB1.2.1 0x827DDE68 PC1.2 0x00721F60 PC1.1 0x0079A910 PC1.0 0x0079AB50 XB1.0 ?.
    static NiObject* CreateObject();
    // Name src: Gamebryo 1.2.2.6. Args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x008C9DC0 XB1.2.1 0x827DDD98 PC1.2 0x007220A0 PC1.1 0x0079AA30 PC1.0 0x0079ACA0 XB1.0 ?.
    virtual void LoadBinary(NiStream& arStream);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x008C9D30 XB1.2.1 0x827DDEE8 PC1.2 0x00722010 PC1.1 0x0079A9B0 PC1.0 0x0079ABF0 XB1.0 ?.
    virtual hkSerializableCinfo* CreateCinfo(bool& arCreated);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    hkConvexSweepShapeCinfo* QCinfoPtr() { bool bCreated; return (hkConvexSweepShapeCinfo*)CreateCinfo(bCreated); }
    // Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
    // FUNCTION PC1.2.1 0x008C9DF0 XB1.2.1 0x827DDDE8 PC1.2 0x007220D0 PC1.1 0x0079AA60 PC1.0 0x0079ACD0 XB1.0 ?.
    virtual void LinkObject(NiStream& stream);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x008C9DB0 XB1.2.1 0x827DDD88 PC1.2 0x00722090 PC1.1 0x0079AA20 PC1.0 0x0079AC90 XB1.0 ?.
    virtual void Init(hkSerializableCinfo* arInfo);
    // FUNCTION PC1.2.1 0x008C9C20 XB1.2.1 0x8261B2E8 PC1.2 0x00721F00 PC1.1 0x0079A8C0 PC1.0 0x0079AB00 XB1.0 ?.
    virtual ~bhkConvexSweepShape();
    // Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
    // FUNCTION PC1.2.1 F0x0068F970 XB1.2.1 ? PC1.2 F0x0060CEB0 PC1.1 F0x004C06E0 PC1.0 F0x00465800 XB1.0 ?.
    virtual void SaveBinary(NiStream& arStream);
};

#endif

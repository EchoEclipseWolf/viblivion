// File src: OR PDB (W:/Altar/Oblivion/Sources/BSHavok/bhkShapePhantom.cpp).
#include "BSHavok/bhkShapePhantom.h"
#include "BSHavok/bhkConvert.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint3.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTransform.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiViewerStrings.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMatrix3.h"
#include <hkdynamics/Phantom/hkShapePhantom.h>
#include <intrin.h>
#include <new>

// FUNCTION PC1.2.1 0x00531FA0 XB1.2.1 0x82286D08 PC1.2 0x00531BA0 PC1.1 0x00526860 PC1.0 0x00526DC0 XB1.0 ?.
// Type location src: inferred.
struct bhkShapePhantomVtableEmitter : bhkShapePhantom
{
    // Name src: inferred.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    virtual hkSerializableCinfo* CreateCinfo(bool&) { return 0; }
};

// INIT PC1.2.1 0x00A12480 XB1.2.1 ? PC1.2 0x00A00600 PC1.1 0x009DDB40 PC1.0 0x009CC4F0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00BA7F6C XB1.2.1 0x82AEC424 PC1.2 0x00B9C96C PC1.1 0x00B6345C PC1.0 0x00B497DC XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(bhkShapePhantom, bhkPhantom);

// GLOBAL PC1.2.1 0x00BA7F68 XB1.2.1 ? PC1.2 0x00B9C968 PC1.1 0x00B63458 PC1.0 0x00B497D8 XB1.0 ?. Name src: OR PDB
UInt32 bhkShapePhantom::iCount;

// FUNCTION PC1.2.1 0x008AED50 XB1.2.1 0x827B7E70 PC1.2 0x00707110 PC1.1 0x00756670 PC1.0 0x00756620 XB1.0 ?.
bhkShapePhantom::~bhkShapePhantom()
{
    bhkSerializable::Kill();
    --iCount;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x008AEE10 XB1.2.1 ? PC1.2 0x007071D0 PC1.1 0x00756750 PC1.0 0x00756700 XB1.0 ?.
void bhkShapePhantom::GetCinfo(hkShapePhantomCinfo& arInfo)
{
    bhkWorldObject::GetCinfo(*(hkWorldObjectCinfo*)&arInfo);
    hkTransform hkt;
    bhkWorldObject::GetTransform(&hkt);
    bhkVector4* pRotation = &arInfo.m_transform.Rot.Col0;
    pRotation[0].FromHK(&hkt.getRotation().getColumn(0));
    pRotation[1].FromHK(&hkt.getRotation().getColumn(1));
    pRotation[2].FromHK(&hkt.getRotation().getColumn(2));
    pRotation[3].FromHK(&hkt.getTranslation());
}

// Converts a Havok vector to a Gamebryo point.

// Name src: EXE. Args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x008AEE90 XB1.2.1 0x827B80F8 PC1.2 0x00707250 PC1.1 0x007567F0 PC1.0 0x007567A0 XB1.0 ?.
void bhkShapePhantom::GetViewerStrings(NiViewerStringsArray* apStrings)
{
    bhkPhantom::GetViewerStrings(apStrings);
    apStrings->Add(NiGetViewerString(ms_RTTI.GetName()));
    NiTransform trn;
    GetTransform(trn);
    apStrings->Add(trn.m_Rotate.GetViewerString("Rot"));
    apStrings->Add(trn.m_Translate.GetViewerString("Trans"));
}

#if OBLIVION_VERSION >= OBLIVION_1_2_0214
// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 F0x005639A0 XB1.2.1 ? PC1.2 F0x00563930 PC1.1 - PC1.0 - XB1.0 -.
void bhkShapePhantom::GetPenetrations(hkCdBodyPairCollector& arCollector)
{
    if (!this)
        return;
    hkShapePhantom* pPhantom = (hkShapePhantom*)phkObject;
    if (pPhantom)
    {
        MarkWrite();
        pPhantom->getPenetrations(arCollector);
        MarkWrite();
    }
}
#endif

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void bhkShapePhantom::SetPosition(const hkVector4& arPos)
{
    hkShapePhantom* pPhantom = this ? (hkShapePhantom*)phkObject : 0;
    if (pPhantom)
    {
        MarkWrite();
        pPhantom->setPosition(arPos, 0.0f);
        MarkWrite();
    }
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void bhkShapePhantom::SetTransform(const hkTransform& arTrans)
{
    hkShapePhantom* pPhantom = this ? (hkShapePhantom*)phkObject : 0;
    if (pPhantom)
    {
        MarkWrite();
        pPhantom->setTransform(arTrans);
        MarkWrite();
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void bhkShapePhantom::GetTransform(hkTransform& arTransform)
{
    hkShapePhantom* pPhantom = this ? (hkShapePhantom*)phkObject : 0;
    if (pPhantom)
    {
        MarkRead();
        arTransform = pPhantom->getTransform();
        MarkRead();
    }
}

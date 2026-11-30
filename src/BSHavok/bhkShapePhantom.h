// File src: OR PDB (W:/Altar/Oblivion/Sources/BSHavok/bhkShapePhantom.h).
#ifndef BSHAVOK_BHKSHAPEPHANTOM_H
#define BSHAVOK_BHKSHAPEPHANTOM_H

#include "BSHavok/bhkPhantom.h"
#include "BSHavok/bhkConvert.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTransform.h"
#include <hkdynamics/phantom/hkShapePhantom.h>
#include "SDK/BSMemory/AlignedNew16.h"
#include "Types.h"

class hkShapePhantom;
class hkCdBodyPairCollector;

// Havok cinfo of a shape phantom: shape and transform.
// Type location src: FNV PDB.
// CLASS hkShapePhantomCinfo. Name src: OR PDB
struct hkShapePhantomCinfo : public hkPhantomCinfo
{
    NEW_DELETE_ALIGNED16
    // FUNCTION PC1.2.1 0x00532250 XB1.2.1 0x82285F38 PC1.2 0x00531EB0 PC1.1 0x00526BD0 PC1.0 0x005270E0 XB1.0 ?.
    hkShapePhantomCinfo() BHK_CINFO_NOTHROW
    {
        bhkVector4* pRotation = &m_transform.Rot.Col0;
        pRotation[0].fY = 0.0f; pRotation[0].fZ = 0.0f; pRotation[0].fW = 0.0f;
        pRotation[1].fX = 0.0f; pRotation[1].fY = 0.0f; pRotation[1].fZ = 0.0f; pRotation[1].fW = 0.0f;
        pRotation[2].fX = 0.0f; pRotation[2].fY = 0.0f; pRotation[2].fZ = 0.0f; pRotation[2].fW = 0.0f;
        m_transform.Rot.Col0.fX = 1.0f;
        m_transform.Rot.Col1.fY = 1.0f;
        m_transform.Rot.Col2.fZ = 1.0f;
        m_transform.Trans.set(0.0f, 0.0f, 0.0f, 0.0f);
    }

    bhkTransform m_transform;            // 20. Name src: OR PDB
};

// Type location src: OR PDB.
// CLASS bhkShapePhantom. Name src: EXE
class bhkShapePhantom : public bhkPhantom
{
public:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x00531F90 XB1.2.1 0x82286D68 PC1.2 0x00531B90 PC1.1 0x00526850 PC1.0 0x00526DB0 XB1.0 ?.
    NiDeclareRTTI;
    virtual hkSerializableCinfo* CreateCinfo(bool& arCreated) = 0;
    // Name src: EXE. Args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x008AEE90 XB1.2.1 0x827B80F8 PC1.2 0x00707250 PC1.1 0x007567F0 PC1.0 0x007567A0 XB1.0 ?.
    virtual void GetViewerStrings(NiViewerStringsArray* apStrings);
    // FUNCTION PC1.2.1 0x008AED50 XB1.2.1 0x827B7E70 PC1.2 0x00707110 PC1.1 0x00756670 PC1.0 0x00756620 XB1.0 ?.
    virtual ~bhkShapePhantom();

    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bhkShapePhantom() { ++iCount; cFlags = 0; }

    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x008AEE10 XB1.2.1 ? PC1.2 0x007071D0 PC1.1 0x00756750 PC1.0 0x00756700 XB1.0 ?.
    void GetCinfo(hkShapePhantomCinfo& arInfo);

    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    hkShapePhantom* Gethk() const { return (hkShapePhantom*)phkObject; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    hkShapePhantom* operator*() { return Gethk(); }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static bhkShapePhantom* Getbhk(const hkWorldObject* apObject) { return (bhkShapePhantom*)const_cast<hkWorldObject*>(apObject)->getUserData(); }
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetPosition(const hkVector4& arPos);
    // Name src: OR PDB
    void SetPosition(const NiPoint3&);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 0x822869E0 PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetPositionAndLinearCast(const hkVector4& arPos, const struct hkLinearCastInput& arInput, class hkCdPointCollector& arCastCollector, class hkCdPointCollector* apStartCollector)
    {
        hkShapePhantom* pPhantom = Gethk();
        if (pPhantom)
        {
            MarkWrite();
            pPhantom->setPositionAndLinearCast(arPos, arInput, arCastCollector, apStartCollector);
            MarkWrite();
        }
    }
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetTransform(const hkTransform& arTrans);
    // Name src: OR PDB
    void SetTransform(const NiTransform&);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void GetTransform(hkTransform& arTransform);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x008AEDC0 XB1.2.1 0x8239DB98 PC1.2 0x00707180 PC1.1 0x007566D0 PC1.0 0x00756680 XB1.0 ?.
    void GetTransform(NiTransform& arTransform)
    {
        hkTransform hkt;
        bhkWorldObject::GetTransform(&hkt);
        HK2NI(&arTransform.m_Rotate, &hkt);
        HK2NI(&arTransform.m_Translate, &hkt.getTranslation());
    }
    // Name src: OR PDB
#if OBLIVION_VERSION >= OBLIVION_1_2_0214
    void GetPenetrations(hkCdBodyPairCollector& arCollector);
#else
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void GetPenetrations(hkCdBodyPairCollector& arCollector)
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

    // GLOBAL PC1.2.1 0x00BA7F68 XB1.2.1 ? PC1.2 0x00B9C968 PC1.1 0x00B63458 PC1.0 0x00B497D8 XB1.0 ?. Name src: OR PDB
    static UInt32 iCount;
};

#endif

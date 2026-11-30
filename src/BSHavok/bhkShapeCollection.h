// File src: OR PDB (W:/Altar/Oblivion/Sources/BSHavok/bhkShapeCollection.h).
#ifndef BSHAVOK_BHKSHAPECOLLECTION_H
#define BSHAVOK_BHKSHAPECOLLECTION_H

#include "BSHavok/bhkShape.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include <hkcollide/shape/collection/hkShapeCollection.h>
#include "Types.h"
#include "BSHavok/bhkCharacterListener.h"

template <class T> class NiTArray;
typedef NiTArray<char*> NiViewerStringsArray;

// CLASS bhkShapeCollection. Name src: EXE
class hkShapeCollection;

class hkVector4;

// Cinfo of shape collections.
// Type location src: FNV PDB.
// CLASS hkShapeCollectionCinfo. Name src: OR PDB
struct hkShapeCollectionCinfo : public hkShapeCinfo
{
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    inline hkShapeCollectionCinfo() {}
};

// Type location src: OR PDB.
class bhkShapeCollection : public bhkShape
{
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static bhkShapeCollection* Getbhk(const hkShape* apShape) { return (bhkShapeCollection*)const_cast<hkShape*>(apShape)->getUserData(); }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    hkShapeKey GetFirstKey();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x008CE4C0 XB1.2.1 ? PC1.2 0x00726790 PC1.1 0x007A23E0 PC1.0 0x007A3000 XB1.0 ?.
    void GetCinfo(hkShapeCollectionCinfo& arInfo);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    hkShapeKey GetNextKey(hkShapeKey aiOldKey);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    const hkShape* GetChildhkShape(hkShapeKey aiKey, hkShapeCollection::ShapeBuffer& arBuffer);
    // Wrapper of the child shape of a key.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bhkShape* GetChildShape(hkShapeKey aKey, hkShapeCollection::ShapeBuffer& arBuffer)
    {
        const hkShape* pChild;
        hkShapeCollection* pSelf;
        return this && (pSelf = static_cast<hkShapeCollection*>(phkObject)) != 0 && (pChild = pSelf->getChildShape(aKey, arBuffer)) != 0
            ? (bhkShape*)pChild->getUserData() : 0;
    }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    hkShapeCollection* operator*() { return (hkShapeCollection*)phkObject; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x00890200 XB1.2.1 0x82798B88 PC1.2 0x006E8600 PC1.1 0x00718FB0 PC1.0 0x0071A400 XB1.0 ?.
    NiDeclareRTTI;
    // Name src: EXE. Args src: OR PDB.
    // FUNCTION PC1.2.1 0x008CE640 XB1.2.1 0x827E42A0 PC1.2 0x00726910 PC1.1 0x007A2540 PC1.0 0x007A3160 XB1.0 ?.
    virtual void GetViewerStrings(NiViewerStringsArray* apStrings);
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bhkShapeCollection() { ++iCount; }
    // Material of the sub shape with the given index. Name src: OR PDB
    virtual MATERIAL_TYPE QSubMaterial(UInt32 auiIndex) = 0;
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x008CE580 XB1.2.1 0x827E4198 PC1.2 0x00726850 PC1.1 0x007A2490 PC1.0 0x007A30B0 XB1.0 ?.
    virtual bool CanShare(NiCloningProcess& arCloneData);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x008CE4D0 XB1.2.1 0x827E40B8 PC1.2 0x007267A0 PC1.1 0x007A23F0 PC1.0 0x007A3010 XB1.0 ?.
    virtual void BuildDisplayGeometry(NiNode* apNode);
    // FUNCTION PC1.2.1 0x008CE450 XB1.2.1 0x827E4060 PC1.2 0x00726720 PC1.1 0x007A2380 PC1.0 0x007A2FA0 XB1.0 ?.
    virtual ~bhkShapeCollection();

    // GLOBAL PC1.2.1 0x00BA816C XB1.2.1 ? PC1.2 0x00B9CB6C PC1.1 0x00B65990 PC1.0 0x00B4BD10 XB1.0 ?. Name src: OR PDB
    static UInt32 iCount;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x007616D0 XB1.2.1 ? PC1.2 F0x008FB380 PC1.1 F0x00499B30 PC1.0 F0x004CD130 XB1.0 ?.
    virtual bhkShapeCollection* FindShapeCollection() { return this; }
};

#endif

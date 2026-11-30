// File src: OR PDB (W:/Altar/Oblivion/Sources/BSHavok/bhkShapeCollection.cpp).
#include "BSHavok/bhkShapeCollection.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiViewerStrings.h"
#include <hkcollide/shape/collection/hkShapeCollection.h>
#include <intrin.h>

// Name src: EXE.
// FUNCTION PC1.2.1 0x00890210 XB1.2.1 0x82798B98 PC1.2 0x006E8610 PC1.1 F0x00720D40 PC1.0 F0x007796B0 XB1.0 ?.

// INIT PC1.2.1 0x00A12AE0 XB1.2.1 ? PC1.2 0x00A00C60 PC1.1 0x009E4A50 PC1.0 0x009D3420 XB1.0 ?.
// GLOBAL PC1.2.1 0x00BA8170 XB1.2.1 0x82AEC65C PC1.2 0x00B9CB70 PC1.1 0x00B65994 PC1.0 0x00B4BD14 XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(bhkShapeCollection, bhkShape);

// GLOBAL PC1.2.1 0x00BA816C XB1.2.1 ? PC1.2 0x00B9CB6C PC1.1 0x00B65990 PC1.0 0x00B4BD10 XB1.0 ?. Name src: OR PDB
UInt32 bhkShapeCollection::iCount;

// FUNCTION PC1.2.1 0x008CE450 XB1.2.1 0x827E4060 PC1.2 0x00726720 PC1.1 0x007A2380 PC1.0 0x007A2FA0 XB1.0 ?.
bhkShapeCollection::~bhkShapeCollection()
{
    bhkSerializable::Kill();
    --iCount;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x008CE4C0 XB1.2.1 ? PC1.2 0x00726790 PC1.1 0x007A23E0 PC1.0 0x007A3000 XB1.0 ?.
void bhkShapeCollection::GetCinfo(hkShapeCollectionCinfo& arInfo)
{
    bhkShape::GetCinfo(arInfo);
}

// Name src: EXE. Args src: OR PDB.
// FUNCTION PC1.2.1 0x008CE640 XB1.2.1 0x827E42A0 PC1.2 0x00726910 PC1.1 0x007A2540 PC1.0 0x007A3160 XB1.0 ?.
void bhkShapeCollection::GetViewerStrings(NiViewerStringsArray* apStrings)
{
    bhkShape::GetViewerStrings(apStrings);
    apStrings->Add(NiGetViewerString(ms_RTTI.GetName()));
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x008CE4D0 XB1.2.1 0x827E40B8 PC1.2 0x007267A0 PC1.1 0x007A23F0 PC1.0 0x007A3010 XB1.0 ?.
void bhkShapeCollection::BuildDisplayGeometry(NiNode* apNode)
{
    hkShapeCollection::ShapeBuffer buffer;
    hkShapeCollection* pCollection = this ? static_cast<hkShapeCollection*>(phkObject) : 0;
    hkShapeKey ikey = pCollection->getFirstKey();
    bhkShape* ps;
    do
    {
        if (ikey == 0xFFFFFFFF)
            break;
        ps = GetChildShape(ikey, buffer);
        ikey = (this ? static_cast<hkShapeCollection*>(phkObject) : 0)->getNextKey(ikey);
        if (!ps)
            break;
        ps->BuildDisplayGeometry(apNode);
    } while (ps);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
hkShapeKey bhkShapeCollection::GetFirstKey()
{
    return ((hkShapeCollection*)phkObject)->getFirstKey();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
hkShapeKey bhkShapeCollection::GetNextKey(hkShapeKey aiOldKey)
{
    return ((hkShapeCollection*)phkObject)->getNextKey(aiOldKey);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
const hkShape* bhkShapeCollection::GetChildhkShape(hkShapeKey aiKey, hkShapeCollection::ShapeBuffer& arBuffer)
{
    return ((hkShapeCollection*)phkObject)->getChildShape(aiKey, arBuffer);
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x008CE580 XB1.2.1 0x827E4198 PC1.2 0x00726850 PC1.1 0x007A2490 PC1.0 0x007A30B0 XB1.0 ?.
bool bhkShapeCollection::CanShare(NiCloningProcess& arCloneData)
{
    hkShapeCollection::ShapeBuffer buffer;
    bool bres = bhkShape::CanShare(arCloneData);
    if (bres)
    {
        for (hkShapeKey ikey = (this ? static_cast<hkShapeCollection*>(phkObject) : 0)->getFirstKey(); ikey != 0xFFFFFFFF;
             ikey = (this ? static_cast<hkShapeCollection*>(phkObject) : 0)->getNextKey(ikey))
        {
            if (!bres)
                break;
            bhkShape* ps = GetChildShape(ikey, buffer);
            if (ps)
                bres = ps->CanShare(arCloneData);
        }
    }
    return bres;
}

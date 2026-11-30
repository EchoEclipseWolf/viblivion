// File src: OR PDB (W:/Altar/Oblivion/Sources/BSShared/BSReference.cpp).
#include "BSShared/BSReference.h"
#include "BSShared/BSStream.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiBoneLODController.h"
#include "Gamebryo2.0/CORELIBS/NiCollision/NiBoundingVolume.h"
#include "Gamebryo2.0/CORELIBS/NiCollision/NiPick.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DPass.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DTextureStage.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiDX9Renderer.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiVBBlock.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiVBChip.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiVBDynamicSet.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAVObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiObjectGroup.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSmartPointer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStream.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTArray.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTArrayImpl.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTList.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTMapBase.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTPointerAllocator.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTPointerMap.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTStringMap.h"
#include "Oblivion/Interface/Tile.h"
#include "SDK/BSMemory/MemoryHeap.h"
#include <string.h>
#include "TESShared/RegionSystem/TESRegion.h"
#include "TESShared/TESModel.h"
#include "TESShared/TESObjectREFR.h"
#include "TESShared/TESTexture.h"
#include "BSShared/BSFurnitureMarker.h"
#include "BSShared/BSParentVelocityModifier.h"
#include "BSShared/BSWindModifier.h"
#include "BSShared/NiBSBoneLODController.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiObjectNET.h"
#include <intrin.h>

// Adds an object to the reference list when its parent's name is a parser
// map key.
// Checked cast of a streamed object to NiAVObject.
// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
static inline NiAVObject* BSStream_AsAVObject(NiObject* apObject)
{
    if (!apObject)
        return 0;
    return apObject->IsKindOf(&NiAVObject::ms_RTTI) ? (NiAVObject*)apObject : 0;
}

// INIT PC1.2.1 0x00A09880 XB1.2.1 ? PC1.2 0x00A04250 PC1.1 0x009E4930 PC1.0 0x009D3300 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3F534 XB1.2.1 0x82A8409C PC1.2 0x00B9E7B4 PC1.1 0x00B65814 PC1.0 0x00B4BB9C XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(BSReference, NiObject);

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x006FDF10 XB1.2.1 0x825ABB40 PC1.2 0x007B6BE0 PC1.1 0x0079F620 PC1.0 0x0079F870 XB1.0 ?.
void BSReference::SetName(const char* apName)
{
    delete pName;
    this->pName = 0;
    if (!apName)
        return;

    UInt32 length = strlen(apName) + 1;
    pName = static_cast<char*>(FormHeap_Allocate(length));
    if (!pName)
        return;
    strcpy(pName, apName);
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x006FDF70 XB1.2.1 0x825ABC20 PC1.2 0x007B6C40 PC1.1 0x0079F680 PC1.0 0x0079F8D0 XB1.0 ?.
NiObject* BSReference::CreateObject()
{
    return new BSReference;
}

// Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
// FUNCTION PC1.2.1 0x006FE090 XB1.2.1 0x825ABDA8 PC1.2 0x007B6D20 PC1.1 0x0079F770 PC1.0 0x0079F9A0 XB1.0 ?.
void BSReference::LoadBinary(NiStream& arStream)
{
    NiObject::LoadBinary(arStream);
    arStream.LoadCString(pName);

    NiTStringMap<NiObjectNET*>* map = static_cast<BSStream&>(arStream).pObjectRefMap;
    const char* reference = this->pName;
    NiObjectNET* pobj = 0;
    if (map && reference)
    {
        map->GetAt(reference, pobj);
        if (pobj)
            arStream.ChangeObject(pobj);
    }
}

// Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
// FUNCTION PC1.2.1 0x006FE020 XB1.2.1 0x825ABC90 PC1.2 0x007B6CC0 PC1.1 0x0079F710 PC1.0 0x0079F940 XB1.0 ?.
bool BSReference::IsEqual(NiObject* apObject)
{
    if (NiObject::IsEqual(apObject))
    {
        BSReference* reference = static_cast<BSReference*>(apObject);
        if (pName && reference->GetName())
            return _stricmp(this->pName, reference->GetName()) == 0;
    }
    return false;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x006FE0F0 XB1.2.1 0x825ABE38 PC1.2 0x007B6D80 PC1.1 0x0079F7D0 PC1.0 0x0079FA00 XB1.0 ?.
NiObject* BSNodeReferences::CreateObject()
{
    return new BSNodeReferences;
}

// Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
// FUNCTION PC1.2.1 0x006FE060 XB1.2.1 0x825ABBE8 PC1.2 0x007B6D00 PC1.1 0x0079F750 PC1.0 0x0079F980 XB1.0 ?.
void BSNodeReferences::LoadBinary(NiStream& arStream)
{
    NiObject::LoadBinary(arStream);
    arStream.ReadMultipleLinkIDs();
}

// Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
// FUNCTION PC1.2.1 0x006FE160 XB1.2.1 0x825ABD08 PC1.2 0x007B6DF0 PC1.1 0x0079F830 PC1.0 0x0079FA60 XB1.0 ?.
void BSNodeReferences::LinkObject(NiStream& arStream)
{
    NiObject::LinkObject(arStream);
    UInt32 iIDs = arStream.GetLinkCount();
    if (!iIDs)
        return;

    RefNodeA.SetSize(iIDs);
    for (UInt32 i = 0; i < iIDs / 2; ++i)
    {
        NiNode* pparent = static_cast<NiNode*>(arStream.GetObjectFromLinkID());
        NiAVObject* pchild = static_cast<NiAVObject*>(
            arStream.GetObjectFromLinkID());
        if (pparent && pchild)
            pparent->AttachChild(pchild, false);
    }
}

// Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
// FUNCTION PC1.2.1 F0x006E7270 XB1.2.1 ? PC1.2 F0x009741F0 PC1.1 F0x00774AF0 PC1.0 F0x0072AB40 XB1.0 ?.
bool BSNodeReferences::RegisterStreamables(NiStream& arStream)
{
    return NiObject::RegisterStreamables(arStream);
}

// Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
// FUNCTION PC1.2.1 0x006FE1D0 XB1.2.1 0x825ABE80 PC1.2 0x007B6E60 PC1.1 0x0079F890 PC1.0 0x0079FAC0 XB1.0 ?.
void BSNodeReferences::SaveBinary(NiStream& arStream)
{
    NiObject::SaveBinary(arStream);
    UInt32 count = RefNodeA.m_usESize;
    UInt32 iIDs = count * 2;
    NiStreamSaveBinary(arStream, iIDs);
    for (UInt32 i = 0; i < count; ++i)
    {
        NiAVObject* pchild = this->RefNodeA.m_pBase[i];
        if (pchild)
        {
            arStream.SaveLinkID(pchild->GetParent());
            arStream.SaveLinkID(pchild);
        }
    }
}

// INIT PC1.2.1 0x00A098A0 XB1.2.1 ? PC1.2 0x00A04270 PC1.1 0x009E4950 PC1.0 0x009D3320 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3F53C XB1.2.1 ? PC1.2 0x00B9E7BC PC1.1 0x00B6581C PC1.0 0x00B4BBA4 XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(BSNodeReferences, NiObject);

// FUNCTION PC1.2.1 0x005706B0 XB1.2.1 ? PC1.2 0x005705D0 PC1.1 0x00563A60 PC1.0 0x00563C00 XB1.0 ?.

// FUNCTION PC1.2.1 0x005706D0 XB1.2.1 0x825A9C00 PC1.2 0x005705F0 PC1.1 0x00563A80 PC1.0 0x00563C20 XB1.0 ?.
template class NiTArray<NiAVObject * >;

// Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
// FUNCTION PC1.2.1 F0x0068F970 XB1.2.1 ? PC1.2 F0x0060CEB0 PC1.1 F0x004C06E0 PC1.0 F0x00465800 XB1.0 ?.
void BSReference::LinkObject(NiStream& arStream)
{
}

// Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
// FUNCTION PC1.2.1 F0x006FDFF0 XB1.2.1 ? PC1.2 F0x00986350 PC1.1 F0x00905740 PC1.0 F0x00905580 XB1.0 ?.
bool BSReference::RegisterStreamables(NiStream& arStream)
{
    return true;
}

// Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
// FUNCTION PC1.2.1 F0x006FE000 XB1.2.1 ? PC1.2 F0x008ECE80 PC1.1 0x0079F6F0 PC1.0 F0x0073F760 XB1.0 ?.
void BSReference::SaveBinary(NiStream& arStream)
{
    NiObject::SaveBinary(arStream);
    arStream.SaveCString(pName);
}

// Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
// FUNCTION PC1.2.1 0x006FE080 XB1.2.1 ? PC1.2 F0x00401230 PC1.1 F0x006D2060 PC1.0 F0x00401500 XB1.0 ?.
bool BSNodeReferences::IsEqual(NiObject* apObject)
{
    return false;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x006FE260 XB1.2.1 0x825ABF88 PC1.2 0x007B6EF0 PC1.1 0x0079F960 PC1.0 0x0079FB30 XB1.0 ?.
bool BSNodeReferences::AddParentRef(BSStream& arStream, NiObject* apObject)
{
    NiAVObject* pchild = BSStream_AsAVObject(apObject);
    NiObjectNET* pparent;
    if (pchild && (pparent = (NiObjectNET*)pchild->GetParent()) != 0)
    {
        const char* pcName = pparent->GetName();
        NiObjectNET* pkFound = 0;
        if (arStream.pObjectRefMap && pcName)
        {
            arStream.pObjectRefMap->GetAt(pcName, pkFound);
            if (pkFound)
            {
                RefNodeA.Add(pchild);
                return true;
            }
        }
    }
    return false;
}

// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiMain/NiObject.cpp).
#include "Gamebryo2.0/CORELIBS/NiMain/NiCloningProcess.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMainSDM.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStream.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiViewerStrings.h"
#include "Gamebryo2.0/CORELIBS/NiSystem/NiSystem.h"
#include <string.h>

#ifdef __clang__
// MSVC folds this onto a twin NiTMapBase instance (LinkFixes.cpp); clang needs a body.
void NiTMapBase<NiTPointerAllocator<unsigned int>, NiObject*, NiObject*>::SetAt(NiObject* key, NiObject* val)
{
    const UInt32 uiIndex = KeyToHashIndex(key);
    for (NiTMapItem<NiObject*, NiObject*>* p = m_ppkHashTable[uiIndex]; p; p = p->m_pkNext)
    {
        if (IsKeysEqual(key, p->m_key))
        {
            p->m_val = val;
            return;
        }
    }
    NiTMapItem<NiObject*, NiObject*>* pkItem = NewItem();
    SetValue(pkItem, key, val);
    pkItem->m_pkNext = m_ppkHashTable[uiIndex];
    m_ppkHashTable[uiIndex] = pkItem;
    ++m_kAllocator.m_uiCount;
}
#endif

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x00560920 XB1.2.1 0x822BBC00 PC1.2 0x005608B0 PC1.1 0x00404FD0 PC1.0 0x00554950 XB1.0 ?.
// INIT PC1.2.1 0x00A09970 XB1.2.1 ? PC1.2 0x00A05980 PC1.1 0x009DB760 PC1.0 0x009CA110 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3F684 XB1.2.1 0x82A85204 PC1.2 0x00BA4584 PC1.1 0x00B019B8 PC1.0 0x00AE7D38 XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRootRTTI(NiObject);

// Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x007005D0 XB1.2.1 0x825F6328 PC1.2 0x008CBEC0 PC1.1 0x006F0F00 PC1.0 0x006F10B0 XB1.0 ?.
NiObject::NiObject()
{
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00700710 XB1.2.1 0x825F63A8 PC1.2 0x008CC000 PC1.1 0x006F1030 PC1.0 0x006F11C0 XB1.0 ?.
NiObject* NiObject::CreateSharedClone(NiCloningProcess& kCloning)
{
    NiObject* pkClone;
    if (kCloning.m_pkCloneMap->GetAt(this, pkClone))
        return pkClone;
    else
        return CreateClone(kCloning);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00700750 XB1.2.1 0x825F6418 PC1.2 0x008CC040 PC1.1 0x006F1060 PC1.0 0x006F11F0 XB1.0 ?.
void NiObject::ProcessClone(NiCloningProcess& kCloning)
{
    // Add this item into a hash table which allows any code with a pointer
    // to "this" to determine if ProcessClone has already been called for
    // this object.
    kCloning.m_pkProcessMap->SetAt(this, true);
}

// Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 F0x004C06E0 PC1.0 F0x00465800 XB1.0 ?.
void NiObject::PostLinkObject(NiStream& kStream) {}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x006F7070 XB1.2.1 ? PC1.2 F0x009567E0 PC1.1 F0x008868F0 PC1.0 F0x00818730 XB1.0 ?.
UInt32 NiObject::GetBlockAllocationSize() const { return 0; }

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 F0x006F7070 XB1.2.1 ? PC1.2 F0x009567E0 PC1.1 F0x008868F0 PC1.0 F0x00818730 XB1.0 ?.
NiObjectGroup* NiObject::GetGroup() const { return 0; }

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x0068F970 XB1.2.1 ? PC1.2 F0x0060CEB0 PC1.1 F0x004C06E0 PC1.0 F0x00465800 XB1.0 ?.
void NiObject::SetGroup(NiObjectGroup* pkGroup) {}

// Name src: Gamebryo 2.3.0.1. Args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00700900 XB1.2.1 0x825F6628 PC1.2 0x008CC1F0 PC1.1 0x006F1200 PC1.0 0x006F1390 XB1.0 ?.
NiObject* NiObject::Clone()
{
    NiCloningProcess kCloning;
    NiObject* pClone = CreateClone(kCloning);
    ProcessClone(kCloning);
    return pClone;
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00700610 XB1.2.1 0x825F62B8 PC1.2 0x008CBF10 PC1.1 0x006F0F50 PC1.0 0x006F10E0 XB1.0 ?.
NiObject* NiObject::Clone(NiCloningProcess& kCloning)
{
    NiObject* pClone = CreateClone(kCloning);
    ProcessClone(kCloning);
    return pClone;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00700770 XB1.2.1 0x825F6430 PC1.2 0x008CC060 PC1.1 0x006F1080 PC1.0 0x006F1210 XB1.0 ?.
void NiObject::CopyMembers(NiObject* pDest, NiCloningProcess& kCloning)
{
    // Add an item into hash table which allows any code with a pointer to
    // "this" to access the cloned copy of "this" (pDest).
    kCloning.m_pkCloneMap->SetAt(this, pDest);
}

// Name & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (int -> SInt32; -bool bSuccessful=; -);assert(bSuccessful; NiObjectPtr -> NiPointer<NiObject>).
// FUNCTION PC1.2.1 0x00700790 XB1.2.1 0x825F6568 PC1.2 0x008CC080 PC1.1 0x006F10A0 PC1.0 0x006F1230 XB1.0 ?.
NiPointer<NiObject> NiObject::CreateDeepCopy()
{
    NiStream stream;
    stream.InsertObject(this);

    char* pBuffer = 0;
    SInt32 iBufferSize = 0;
    stream.Save(pBuffer, iBufferSize);
    stream.Load(pBuffer, iBufferSize);
    NiPointer<NiObject> spCopy = stream.GetObjectAt(0);
    delete[] pBuffer;
    return spCopy;
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x007008A0 XB1.2.1 0x825F66D8 PC1.2 0x008CC190 PC1.1 0x006F11A0 PC1.0 0x006F1330 XB1.0 ?.
void NiObject::LoadBinary(NiStream& stream)
{
    if (stream.GetFileVersion() >= NiStream::GetVersion(5, 0, 0, 6) &&
        stream.GetFileVersion() < NiStream::GetVersion(10, 1, 0, 114))
    {
        unsigned int uiID;
        NiStreamLoadBinary(stream, uiID);
        SetGroup(stream.GetGroupFromID(uiID));
    }
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x0068F970 XB1.2.1 ? PC1.2 F0x0060CEB0 PC1.1 F0x004C06E0 PC1.0 F0x00465800 XB1.0 ?.
void NiObject::LinkObject(NiStream& stream)
{
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00700650 XB1.2.1 0x825F6308 PC1.2 0x008CBF40 PC1.1 0x006F0F90 PC1.0 0x006F1120 XB1.0 ?.
bool NiObject::RegisterStreamables(NiStream& stream)
{
    return stream.RegisterSaveObject(this);
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00700670 XB1.2.1 0x825F6448 PC1.2 0x008CBF60 PC1.1 0x006F0FA0 PC1.0 0x006F1130 XB1.0 ?.
bool NiObject::IsEqual(NiObject* pObject)
{
    if ( !pObject )
        return false;

    if ( strcmp(GetRTTI()->GetName(),pObject->GetRTTI()->GetName()) != 0 )
        return false;

    return true;
}

// Name src: EXE. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x007009A0 XB1.2.1 0x825F6768 PC1.2 0x008CC290 PC1.1 0x006F1280 PC1.0 0x006F1410 XB1.0 ?.
void NiObject::GetViewerStrings(NiViewerStringsArray* pStrings)
{
    pStrings->Add(NiGetViewerString(NiObject::ms_RTTI.GetName()));
    pStrings->Add(NiGetViewerString("this",this));
    pStrings->Add(NiGetViewerString("m_uiRefCount",GetRefCount()));
}

// FUNCTION PC1.2.1 F0x007006E0 XB1.2.1 ? PC1.2 F0x008CBFD0 PC1.1 0x006F1010 PC1.0 0x006F11A0 XB1.0 ?.

// Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0055ACE0 XB1.2.1 0x825F6370 PC1.2 0x008CBEF0 PC1.1 0x006F0F30 PC1.0 F0x0054F970 XB1.0 ?.
NiObject::~NiObject()
{
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00700640 XB1.2.1 ? PC1.2 F0x007B3420 PC1.1 0x006F0F80 PC1.0 0x006F1110 XB1.0 ?.
NiObject* NiObject::CreateClone(NiCloningProcess& kCloning)
{ 
    // Default behavior of cloning is to share.
    return this; 
}


// INIT PC1.2.1 0x00A09960 XB1.2.1 ? PC1.2 0x00A05970 PC1.1 0x009DB750 PC1.0 0x009CA100 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3F680 XB1.2.1 ? PC1.2 0x00BA4580 PC1.1 0x00B019B4 PC1.0 0x00AE7D34 XB1.0 ?. Name src: Gamebryo 1.2.2.6
static NiMainSDM NiMainSDMObject;

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x0068F970 XB1.2.1 ? PC1.2 F0x0060CEB0 PC1.1 F0x004C06E0 PC1.0 F0x00465800 XB1.0 ?.
void NiObject::SaveBinary(NiStream& stream)
{
}

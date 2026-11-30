// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiMain/NiSkinInstance.cpp).
#include "Gamebryo2.0/CORELIBS/NiMain/NiAVObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCloningProcess.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSkinData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSkinInstance.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSkinPartition.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStream.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiViewerStrings.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// INIT PC1.2.1 0x00A0A1C0 XB1.2.1 ? PC1.2 0x00A061D0 PC1.1 0x009DEE50 PC1.0 0x009CD820 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3FF1C XB1.2.1 0x82A8574C PC1.2 0x00BA4E1C PC1.1 0x00B6395C PC1.0 0x00B49CE4 XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(NiSkinInstance, NiObject);

// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
NiSkinInstance::NiSkinInstance()
    : m_spSkinData(0), m_spSkinPartition(0), m_pkRootParent(0),
      m_ppkBones(0), m_uiFrameID(0xFFFFFFFF), m_uiNumMatrices(0),
      m_pvBoneMatrices(0), m_uiNumRegisters(0),
      m_pvSkinToWorldWorldToSkinMatrix(0)
{
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (+pBone=m_ppkBones[i];).
// FUNCTION PC1.2.1 0x0072BB30 XB1.2.1 0x82623DE0 PC1.2 0x008F7530 PC1.1 0x00767A20 PC1.0 0x00767D10 XB1.0 ?.
void NiSkinInstance::UpdateModelBound(NiBound& kBound)
{
    NiBound kWorldBound;

    NiAVObject* pBone = m_ppkBones[0];
    const NiSkinData::BoneData* pkBoneData = m_spSkinData->GetBoneData();
    kWorldBound.Update(pkBoneData[0].m_kBound, pBone->GetWorldTransform());
    unsigned int uiBones = m_spSkinData->GetBoneCount();

    for (unsigned int i = 1; i < uiBones; i++)
    {
        NiBound kBoneBound;
        pBone = m_ppkBones[i];

        pBone = m_ppkBones[i];
        kBoneBound.Update(pkBoneData[i].m_kBound, pBone->GetWorldTransform());
        kWorldBound.Merge(&kBoneBound);
    }

    NiTransform kWorldToSkin, kWorldToRootParent;
    m_pkRootParent->GetWorldTransform().Invert(kWorldToRootParent);
    kWorldToSkin = m_spSkinData->GetRootParentToSkin() * kWorldToRootParent;
    kBound.Update(kWorldBound, kWorldToSkin);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0072BC00 XB1.2.1 0x82623D78 PC1.2 0x008F7600 PC1.1 0x00767AF0 PC1.0 0x00767DE0 XB1.0 ?.
void NiSkinInstance::CopyMembers(NiSkinInstance* pkDest, NiCloningProcess& kCloning)
{
    NiObject::CopyMembers(pkDest, kCloning);
    pkDest->m_spSkinData = m_spSkinData;
    pkDest->m_spSkinPartition = m_spSkinPartition;
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0072BCA0 XB1.2.1 0x82623A30 PC1.2 0x008F76A0 PC1.1 0x00767B80 PC1.0 0x00767E70 XB1.0 ?.
bool NiSkinInstance::NeedClone(NiCloningProcess& kCloning) const
{
    // If no bones were cloned, the NiSkinInstance does not need to be cloned.

    bool bCloned;
    NiObject* pkClone;

    bCloned = kCloning.m_pkCloneMap->GetAt(m_pkRootParent, pkClone);

    if (bCloned)
        return true;

    unsigned int uiBoneCount = m_spSkinData->GetBoneCount();
    for (unsigned int i = 0; i < uiBoneCount; i++)
    {
        bCloned = kCloning.m_pkCloneMap->GetAt(m_ppkBones[i], pkClone);
        if (bCloned)
            return true;
    }

    return false;
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0072BFA0 XB1.2.1 0x82624068 PC1.2 0x008F79A0 PC1.1 0x00767E80 PC1.0 0x00768170 XB1.0 ?.
NiObject* NiSkinInstance::CreateClone(NiCloningProcess& kCloning)
{
    if (!NeedClone(kCloning))
        return this;

    NiSkinInstance* pkSkinInstance = new NiSkinInstance;
    CopyMembers(pkSkinInstance, kCloning);

    NiObject* pkClone;
    bool bCloned = kCloning.m_pkCloneMap->GetAt(m_pkRootParent, pkClone);
    pkSkinInstance->m_pkRootParent = bCloned ? 
        (NiAVObject*) pkClone : (NiAVObject*) m_pkRootParent;
    
    unsigned int uiBoneCount = m_spSkinData->GetBoneCount();
    
    pkSkinInstance->m_ppkBones = new NiAVObject*[uiBoneCount];
    
    for (unsigned int i = 0; i < uiBoneCount; i++)
    {
        bCloned = kCloning.m_pkCloneMap->GetAt(m_ppkBones[i], pkClone);
        pkSkinInstance->m_ppkBones[i] = bCloned ?
            (NiAVObject*) pkClone : (NiAVObject*) m_ppkBones[i];
    }
    return pkSkinInstance;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0072BAA0 XB1.2.1 0x82623AC0 PC1.2 0x008F74A0 PC1.1 0x00767980 PC1.0 0x00767C70 XB1.0 ?.
void NiSkinInstance::LoadBinary(NiStream& kStream)
{
    NiObject::LoadBinary(kStream);

    kStream.ReadLinkID();   // m_spSkinData
    if (kStream.GetFileVersion() >= NiStream::GetVersion(10, 1, 0, 101))
    {
        kStream.ReadLinkID(); // m_spSkinPartition;
    }
    kStream.ReadLinkID();   // m_spRootParent

    kStream.ReadMultipleLinkIDs();  // m_ppkBones
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0072BDB0 XB1.2.1 0x82623B20 PC1.2 0x008F77B0 PC1.1 0x00767C80 PC1.0 0x00767F70 XB1.0 ?.
void NiSkinInstance::LinkObject(NiStream& kStream)
{
    NiObject::LinkObject(kStream);

    m_spSkinData = (NiSkinData*) kStream.GetObjectFromLinkID();
    if (kStream.GetFileVersion() >= NiStream::GetVersion(10, 1, 0, 101))
    {
        m_spSkinPartition = (NiSkinPartition*) kStream.GetObjectFromLinkID();
    }
    m_pkRootParent = (NiAVObject*) kStream.GetObjectFromLinkID();
    
    unsigned int uiBoneCount = kStream.GetNumberOfLinkIDs();
    m_ppkBones = new NiAVObject*[uiBoneCount];

    for (unsigned int i = 0; i < uiBoneCount; i++)
    {
        m_ppkBones[i] = (NiAVObject*) kStream.GetObjectFromLinkID();
    }
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0072BE70 XB1.2.1 0x82623F20 PC1.2 0x008F7870 PC1.1 0x00767D60 PC1.0 0x00768050 XB1.0 ?.
void NiSkinInstance::PostLinkObject(NiStream& kStream)
{
    // m_spSkinData's skin partition may not be valid in LinkObject
    if (kStream.GetFileVersion() < NiStream::GetVersion(10, 1, 0, 101))
    {
        if (m_spSkinData)
        {
            // Move skin partition to NiSkinInstance from NiSkinData, in
            // older NIF files.
            m_spSkinPartition = m_spSkinData->GetSkinPartition(true);
            m_spSkinData->SetSkinPartition(NULL, true);
        }
    }
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0072BED0 XB1.2.1 0x82623BE8 PC1.2 0x008F78D0 PC1.1 0x00767DC0 PC1.0 0x007680B0 XB1.0 ?.
bool NiSkinInstance::RegisterStreamables(NiStream& kStream)
{
    if (!NiObject::RegisterStreamables(kStream))
        return false;

    m_spSkinData->RegisterStreamables(kStream);
    if (m_spSkinPartition)
        m_spSkinPartition->RegisterStreamables(kStream);

    m_pkRootParent->RegisterStreamables(kStream);

    unsigned int i, uiBoneCount = m_spSkinData->GetBoneCount();

    for (i = 0; i < uiBoneCount; i++)
    {
        m_ppkBones[i]->RegisterStreamables(kStream);
    }

    return true;
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0072C0D0 XB1.2.1 0x82623F88 PC1.2 0x008F7AD0 PC1.1 0x00767FA0 PC1.0 0x00768290 XB1.0 ?.
void NiSkinInstance::SaveBinary(NiStream& kStream)
{
    NiObject::SaveBinary(kStream);

    kStream.SaveLinkID(m_spSkinData);
    kStream.SaveLinkID(m_spSkinPartition);
    kStream.SaveLinkID(m_pkRootParent);

    unsigned int i, uiBoneCount = m_spSkinData->GetBoneCount();
    
    NiStreamSaveBinary(kStream, uiBoneCount);

    for (i = 0; i < uiBoneCount; i++)
    {
        kStream.SaveLinkID(m_ppkBones[i]);
    }
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0072BF40 XB1.2.1 0x82623CB8 PC1.2 0x008F7940 PC1.1 0x00767E20 PC1.0 0x00768110 XB1.0 ?.
bool NiSkinInstance::IsEqual(NiObject* pkObject)
{
    if (!NiObject::IsEqual(pkObject))
        return false;

    NiSkinInstance* pkSkinInstance = (NiSkinInstance*) pkObject;

    if (!m_spSkinData->IsEqual(pkSkinInstance->m_spSkinData))
        return false;
    
    if (m_spSkinPartition &&
        !m_spSkinPartition->IsEqual(pkSkinInstance->m_spSkinPartition))
    {
        return false;
    }
    else if (!m_spSkinPartition && pkSkinInstance->m_spSkinPartition)
    {
        return false;
    }

    return true;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
static int CompareBoneNames(const void* pvName0, const void* pvName1)
{
    if (!pvName0)
        return 1;
    if (!pvName1)
        return -1;
    return strcmp(*static_cast<const char* const*>(pvName0),
        *static_cast<const char* const*>(pvName1));
}

// Name src: EXE. Args & locals src: OR PDB. Body src: Gamebryo 2.3.0.1 (restructured).
// FUNCTION PC1.2.1 0x0072C160 XB1.2.1 0x82624198 PC1.2 0x008F7B60 PC1.1 0x00768030 PC1.0 0x00768320 XB1.0 ?.
void NiSkinInstance::GetViewerStrings(NiViewerStringsArray* pkStrings)
{
    NiObject::GetViewerStrings(pkStrings);

    pkStrings->Add(NiGetViewerString(ms_RTTI.GetName()));

    NiAVObject* pkParent = GetRootParent(); 
    if (pkParent != NULL)
    {
        pkStrings->Add(NiGetViewerString("Root Parent", pkParent->GetName()));
    }

    NiSkinData* pkSkinData = GetSkinData(); 
    if (pkSkinData != NULL)
    {
        const NiSkinPartition* pkPartition = m_spSkinPartition;
        unsigned int uiPartitions = (pkPartition == NULL) ?
            0 : pkPartition->GetPartitionCount();

        pkStrings->Add(NiGetViewerString("Hardware partitions", uiPartitions));

        unsigned int uiBones = pkSkinData->GetBoneCount();
        pkStrings->Add(NiGetViewerString("Bone Count", uiBones));

        const char** ppcNames = new const char*[uiBones];
        unsigned int b;

        for (b = 0; b < uiBones; b++)
        {
            ppcNames[b] = m_ppkBones[b]->GetName();
        }

        qsort(ppcNames, uiBones, sizeof(ppcNames[0]), CompareBoneNames);

        for (b = 0; b < uiBones; b++)
        {
            char acBone[10];
            NiSprintf(acBone, 10, "  %3d", b);
            pkStrings->Add(NiGetViewerString(acBone,
                (ppcNames[b] == NULL) ? "<noname>" : ppcNames[b]));
        }

        NiFree(ppcNames);
    }
}

// FUNCTION PC1.2.1 0x0056CDC0 XB1.2.1 0x822CA358 PC1.2 0x0056CCE0 PC1.1 0x005603F0 PC1.0 0x005609E0 XB1.0 ?.

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0072BD10 XB1.2.1 ? PC1.2 0x008F7710 PC1.1 0x00767BF0 PC1.0 0x00767EE0 XB1.0 ?.
NiObject* NiSkinInstance::CreateObject()
{
    return new NiSkinInstance;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x0072BAE0 XB1.2.1 ? PC1.2 0x008F74E0 PC1.1 0x007679C0 PC1.0 0x00767CB0 XB1.0 ?.

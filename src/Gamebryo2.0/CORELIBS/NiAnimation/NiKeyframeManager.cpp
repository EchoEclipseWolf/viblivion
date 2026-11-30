// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiAnimation/NiKeyframeManager.cpp).
#include <assert.h>
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiAnimationPCH.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiControllerManager.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiControllerSequence.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiKeyframeManager.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiSequence.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiTransformController.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCamera.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiDynamicEffect.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiGeometry.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiImageReader.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiOldScreenSpace.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiScreenTexture.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSkinPartition.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSmartPointer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStream.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTArray.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTList.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTMapBase.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTPointerMap.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTStringMap.h"

// INIT PC1.2.1 0x00A05E20 XB1.2.1 ? PC1.2 0x00A12EA0 PC1.1 0x009E1AA0 PC1.0 0x009D0470 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3E074 XB1.2.1 0x82A86D58 PC1.2 0x00BA8E5C PC1.1 0x00B64C04 PC1.0 0x00B4AF8C XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(NiKeyframeManager, NiTimeController);

// FUNCTION PC1.2.1 0x006E0FA0 XB1.2.1 ? PC1.2 0x0097D4C0 PC1.1 0x00780C50 PC1.0 0x00780E20 XB1.0 ?.
template NiTMapBase<NiTPointerAllocator<unsigned int>, const char *, NiPointer<NiSequence> >::~NiTMapBase();

// FUNCTION PC1.2.1 0x006E0FF0 XB1.2.1 ? PC1.2 0x0097D510 PC1.1 0x00780E40 PC1.0 0x00781010 XB1.0 ?.
template <>
NiTPointerMap<char const *,NiPointer<NiSequence> >::~NiTPointerMap()
{
    this->RemoveAll();
}

// FUNCTION PC1.2.1 0x006E1060 XB1.2.1 ? PC1.2 0x0097D580 PC1.1 0x00780EB0 PC1.0 0x007810B0 XB1.0 ?.
template <>
NiTStringTemplateMap<NiTPointerMap<char const *, NiPointer<NiSequence > >, NiPointer<NiSequence > >::~NiTStringTemplateMap()
{
    if (m_bCopy)
    {
        for (UInt32 i = 0; i < m_uiHashSize; i++)
        {
            NiTMapItem<const char*, NiPointer<NiSequence > >* pkItem = m_ppkHashTable[i];
            while (pkItem)
            {
                NiTMapItem<const char*, NiPointer<NiSequence > >* save = pkItem;
                pkItem = pkItem->m_pkNext;
                delete[] (char*)save->m_key;
            }
        }
    }
}

// Name src: EXE.
// FUNCTION PC1.2.1 0x006E10B0 XB1.2.1 ? PC1.2 0x0097D5D0 PC1.1 0x00780F80 PC1.0 0x00781160 XB1.0 ?.

NiKeyframeManager::LinkRecord* NiKeyframeManager::ms_pkLinkRecord = 0;

// Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006E18D0 XB1.2.1 0x82689D38 PC1.2 0x0097DDF0 PC1.1 0x007817E0 PC1.0 0x007819C0 XB1.0 ?.
NiKeyframeManager::NiKeyframeManager() : m_kMap(37, false)
{
}

// Gamebryo 1.2 declares no destructor: the compiler-generated one has no vtable store.
// Name src: EXE.
// FUNCTION PC1.2.1 0x006E1980 XB1.2.1 0x825E1208 PC1.2 0x0097DEA0 PC1.1 0x007818A0 PC1.0 0x00781A80 XB1.0 ?.
// Name src: EXE.
// FUNCTION PC1.2.1 0x006E19E0 XB1.2.1 0x82689DC0 PC1.2 0x0097DF00 PC1.1 0x00783D60 PC1.0 0x007831C0 XB1.0 ?.

// FUNCTION PC1.2.1 0x006E0EF0 XB1.2.1 ? PC1.2 0x0097D410 PC1.1 0x00780BB0 PC1.0 0x00780D80 XB1.0 ?.
NiKeyframeManager::LinkRecord::LinkRecord()
{
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
bool NiKeyframeManager::Add(NiSequence* sequence)
{
    if (!sequence)
        return false;
    m_kMap.SetAt(sequence->GetName(), sequence);
    return true;
}

// Name & args src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x006E11E0 XB1.2.1 0x82689E20 PC1.2 0x0097D6E0 PC1.1 0x007810F0 PC1.0 0x007812D0 XB1.0 ?.
bool NiKeyframeManager::Add(const char* pcSequenceFile, const char* pcSequenceName,
    UInt32 uiIndex)
{
    NiPointer<NiSequence> spSequence =
        NiSequence::CreateFromKFFile(pcSequenceFile, uiIndex, pcSequenceName);
    if (!spSequence)
        return false;
    if (pcSequenceName)
        spSequence->SetName(pcSequenceName);
    const char* name = spSequence->GetName();
    m_kMap.SetAt(name, spSequence);
    return true;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006E1A00 XB1.2.1 0x82689F18 PC1.2 0x0097DF20 PC1.1 0x007818F0 PC1.0 0x00781AD0 XB1.0 ?.
NiObject* NiKeyframeManager::CreateObject()
{
    return new NiKeyframeManager;
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006E12C0 XB1.2.1 0x82689F60 PC1.2 0x0097D7C0 PC1.1 0x007811C0 PC1.0 0x007813A0 XB1.0 ?.
void NiKeyframeManager::LoadBinary(NiStream& kStream)
{
    NiTimeController::LoadBinary(kStream);

    if (kStream.GetFileVersion() < NiStream::GetVersion(4, 1, 0, 3))
    {
        // Handle loading old files here.

        unsigned int uiNumSequences;
        NiStreamLoadBinary(kStream, uiNumSequences);

        while (uiNumSequences--)
        {
            NiBool bSaveURL;
            NiStreamLoadBinary(kStream, bSaveURL);

            char* pcName = NULL;
            kStream.LoadCString(pcName);

            if (bSaveURL)
            {
                char* pcFileName = 0;
                kStream.LoadCString(pcFileName);

                unsigned int uiFileNum;
                NiStreamLoadBinary(kStream, uiFileNum);

                bool bSuccess = Add(pcFileName, pcName, uiFileNum);
                assert(bSuccess);
                delete[] pcFileName;
                delete[] pcName;
            }
            else
            {
                ms_pkLinkRecord = new LinkRecord;

                ms_pkLinkRecord->m_kSequenceNames.Add(pcName);

                unsigned int uiTextKeyReference;
                NiStreamLoadBinary(kStream, uiTextKeyReference);
                ms_pkLinkRecord->m_kTextKeyReferences.Add(uiTextKeyReference);

                kStream.ReadLinkID();

                unsigned int uiNumKeys;
                NiStreamLoadBinary(kStream, uiNumKeys);
                ms_pkLinkRecord->m_kNumSequenceKeys.Add(uiNumKeys);

                while (uiNumKeys--)
                {
                    char* pcKeyName = 0;
                    kStream.LoadCString(pcKeyName);
                    ms_pkLinkRecord->m_kObjectName.Add(pcKeyName);

                    kStream.ReadLinkID();
                }
            }
        }

        return;
    }

    unsigned int uiNumLinkIDs = 0;

    unsigned int uiNumSequences;
    NiStreamLoadBinary(kStream, uiNumSequences);
    while (uiNumSequences--)
    {
        NiBool bSaveURL;
        NiStreamLoadBinary(kStream, bSaveURL);
        if (bSaveURL)
        {
            char* pcName = NULL;
            kStream.LoadCString(pcName);

            char* pcFileName = NULL;
            kStream.LoadCString(pcFileName);

            unsigned int uiFileNum;
            NiStreamLoadBinary(kStream, uiFileNum);

            bool bSuccess = Add(pcFileName, pcName, uiFileNum);
            assert(bSuccess);
            delete[] pcName;
            delete[] pcFileName;
        }
        else
        {
            kStream.ReadLinkID();
            uiNumLinkIDs++;
        }
    }
    kStream.SetNumberOfLinkIDs(uiNumLinkIDs);

}

// Name & args src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x006E16A0 XB1.2.1 0x82689B18 PC1.2 0x0097DBA0 PC1.1 0x007815A0 PC1.0 0x00781780 XB1.0 ?.
void NiKeyframeManager::LinkObject(NiStream& kStream)
{
    NiTimeController::LinkObject(kStream);
    
    unsigned int ui;

    if (kStream.GetFileVersion() < NiStream::GetVersion(4, 1, 0, 3))
    {
        const UInt32 count = ms_pkLinkRecord->m_kNumSequenceKeys.GetSize();
        UInt32 objectIndex = 0;
        for (UInt32 uj = 0; uj < count; ++uj)
        {
            char* pcName = ms_pkLinkRecord->m_kSequenceNames.GetAt(uj);
            NiSequence* pkSequence = new NiSequence(pcName, 12, 12);
            delete[] pcName;
            pkSequence->SetTextKeyReference(
                ms_pkLinkRecord->m_kTextKeyReferences.GetAt(uj));
            NiTextKeyExtraData* pkTextKeys = static_cast<NiTextKeyExtraData*>(
                kStream.GetObjectFromLinkID());
            pkSequence->SetTextKeys(pkTextKeys);
            UInt32 uiNumKeys = ms_pkLinkRecord->m_kNumSequenceKeys.GetAt(uj);
            while (uiNumKeys--)
            {
                char* pcKeyName =
                    ms_pkLinkRecord->m_kObjectName.GetAt(objectIndex++);
                NiTransformController* pkKFController =
                    static_cast<NiTransformController*>(
                        kStream.GetObjectFromLinkID());
                pkSequence->AddNameControllerPair(pcKeyName, pkKFController);
                delete[] pcKeyName;
            }
            const char* sequenceName = pkSequence->GetName();
            m_kMap.SetAt(sequenceName, pkSequence);
        }
        delete ms_pkLinkRecord;
        ms_pkLinkRecord = 0;
    }
    else
    {
        unsigned int uiSize = kStream.GetNumberOfLinkIDs();
        for (ui = 0; ui < uiSize; ui++)
        {
            NiSequence* pkSequence = static_cast<NiSequence*>(
                kStream.GetObjectFromLinkID());
            const char* sequenceName = pkSequence->GetName();
            m_kMap.SetAt(sequenceName, pkSequence);
        }
    }
}

// Name & args src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 F0x00754EA0 XB1.2.1 ? PC1.2 F0x0097D400 PC1.1 F0x0072A020 PC1.0 F0x00780D70 XB1.0 ?.
bool NiKeyframeManager::RegisterStreamables(NiStream& kStream)
{
    return NiTimeController::RegisterStreamables(kStream);
}

// Name & args src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 F0x00754EB0 XB1.2.1 ? PC1.2 F0x0091A460 PC1.1 F0x007A8910 PC1.0 F0x0072A260 XB1.0 ?.
void NiKeyframeManager::SaveBinary(NiStream& kStream)
{
    NiTimeController::SaveBinary(kStream);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x006D0540 XB1.2.1 ? PC1.2 F0x00919150 PC1.1 F0x007A8920 PC1.0 F0x0072A270 XB1.0 ?.
bool NiKeyframeManager::IsEqual(NiObject* pkObject)
{
    return NiTimeController::IsEqual(pkObject);
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x006E11A0 XB1.2.1 ? PC1.2 0x0097D6C0 PC1.1 0x007817C0 PC1.0 0x00784030 XB1.0 ?.
template class NiTStringPointerMap<NiPointer<NiSequence > >;

// FUNCTION PC1.2.1 0x006E11C0 XB1.2.1 ? PC1.2 0x0097DDD0 PC1.1 0x00781880 PC1.0 0x007812A0 XB1.0 ?.
template class NiTStringTemplateMap<NiTPointerMap<char const *, NiPointer<NiSequence > >, NiPointer<NiSequence > >;

template class NiTStringPointerMap<NiPointer<NiSequence > >;

// FUNCTION PC1.2.1 0x006E0FC0 XB1.2.1 ? PC1.2 0x0097D4E0 PC1.1 0x006E3F70 PC1.0 0x006E4110 XB1.0 ?.
template class NiTStringPointerMap<NiPointer<NiSequence > >;


// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 F0x008B8350 XB1.2.1 ? PC1.2 F0x0097C950 PC1.1 F0x00729940 PC1.0 F0x007796E0 XB1.0 ?.
bool NiKeyframeManager::TargetIsRequiredType() const
{
    return false;
}

// 1.0/1.1 copies of inline and template functions this file compiled, kept unfolded.
// FUNCTION PC1.2.1 - XB1.2.1 ? PC1.2 - PC1.1 0x007810E0 PC1.0 0x007812C0 XB1.0 ?.

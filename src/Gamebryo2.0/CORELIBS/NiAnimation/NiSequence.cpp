// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiAnimation/NiSequence.cpp).
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiAnimationPCH.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiSequence.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiSequenceStreamHelper.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiTransformController.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSmartPointer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStream.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStringExtraData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTArray.h"
#include "SDK/BSMemory/MemoryHeap.h"
#include <string.h>

// INIT PC1.2.1 0x00A04920 XB1.2.1 ? PC1.2 0x00A119A0 PC1.1 0x009E05A0 PC1.0 0x009CEF70 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3DB20 XB1.2.1 0x82A86CD4 PC1.2 0x00BA8908 PC1.1 0x00B646B0 PC1.0 0x00B4AA38 XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(NiSequence, NiObject);

// Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006D7E60 XB1.2.1 ? PC1.2 0x00974540 PC1.1 0x00777F70 PC1.0 0x007781E0 XB1.0 ?.
template <>
inline NiTArray<NiPointer<NiTransformController> >::~NiTArray()
{
    delete[] m_pBase;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: NiTArray<NiPointer<NiControllerSequence> >::SetSize (identical
// instance; folded into it in 1.2.1).
// FUNCTION PC1.2.1 F0x006C4510 XB1.2.1 ? PC1.2 F0x0095F5B0 PC1.1 0x00777FA0 PC1.0 0x00778210 XB1.0 ?.
template <>
void NiTArray<NiPointer<NiTransformController> >::SetSize(unsigned int uiMaxSize)
{
    if (uiMaxSize == m_usMaxSize)
        return;

    unsigned short i;
    if (uiMaxSize < m_usSize)
    {
        for (i = static_cast<unsigned short>(uiMaxSize); i < m_usSize; ++i)
        {
            if (m_pBase[i] != NiPointer<NiTransformController>(0))
            {
                m_pBase[i] = NiPointer<NiTransformController>(0);
                --m_usESize;
            }
        }
        m_usSize = static_cast<unsigned short>(uiMaxSize);
    }

    NiPointer<NiTransformController>* pSaveBase = m_pBase;
    m_usMaxSize = static_cast<unsigned short>(uiMaxSize);
    if (uiMaxSize > 0)
    {
        m_pBase = new NiPointer<NiTransformController>[m_usMaxSize];
        for (i = 0; i < m_usSize; ++i)
            m_pBase[i] = pSaveBase[i];
        for (i = m_usSize; i < m_usMaxSize; ++i)
            m_pBase[i] = NiPointer<NiTransformController>(0);
    }
    else
        m_pBase = 0;
    delete[] pSaveBase;
}

// Args src: OR PDB.
// FUNCTION PC1.2.1 0x006D80C0 XB1.2.1 0x8267F8E8 PC1.2 0x00974690 PC1.1 0x007783E0 PC1.0 0x00778650 XB1.0 ?.
NiSequence::NiSequence(const char* pcName, UInt32 uiInitSize, UInt32 uiGrowBy)
{
    if (pcName)
    {
        UInt32 size = strlen(pcName) + 1;
        m_pcName = new char[size];
        NiStrcpy(m_pcName, size, pcName);
    }
    else
    {
        m_pcName = NULL;
    }
    m_kObjectName.SetSize(uiInitSize);
    m_kObjectName.SetGrowBy(uiGrowBy);
    m_kCtrl.SetSize(uiInitSize);
    m_kCtrl.SetGrowBy(uiGrowBy);
    m_spTextKeys = 0;
    m_uiTextKeyReference = 0;
}

// Args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006D8200 XB1.2.1 0x8267FA00 PC1.2 0x009747D0 PC1.1 0x00778530 PC1.0 0x007787A0 XB1.0 ?.
NiSequence::~NiSequence()
{
    delete[] m_pcName;
    for (unsigned int i = 0; i < m_kCtrl.GetSize(); i++)
    {
        // There should be same number of items in m_kCtrl and m_kObjectName.
        m_kCtrl.RemoveAt(i) = 0;
        delete[] m_kObjectName.RemoveAt(i);
    }
}

// Name & args src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x006D7E10 XB1.2.1 0x8267F630 PC1.2 0x00974490 PC1.1 0x00777EA0 PC1.0 0x00778120 XB1.0 ?.
void NiSequence::SetName(const char* pcName)
{
    delete[] m_pcName;
    m_pcName = NULL;
    if (pcName)
    {
        size_t length = strlen(pcName) + 1;
        m_pcName = new char[length];
        NiStrcpy(m_pcName, length, pcName);
    }
}

// Name src: Gamebryo 1.2.2.6. Args & locals src: OR PDB.
// FUNCTION PC1.2.1 F0x006C4510 XB1.2.1 ? PC1.2 F0x0095F5B0 PC1.1 0x00777FA0 PC1.0 0x00778210 XB1.0 ?.
// Name src: Gamebryo 1.2.2.6. Args & locals src: OR PDB.
// FUNCTION PC1.2.1 F0x006D7F60 XB1.2.1 ? PC1.2 F0x007B73F0 PC1.1 0x00778280 PC1.0 0x007784F0 XB1.0 ?.

// GLOBAL PC1.2.1 0x00B3DAEC XB1.2.1 ? PC1.2 0x00BA88D4 PC1.1 0x00B64674 PC1.0 0x00B4A9FC XB1.0 ? `NiTArray<NiPointer<NiTransformController> >::SetAt'::`2'::$S1. Name src: inferred
// GLOBAL PC1.2.1 0x00B3DAE8 XB1.2.1 ? PC1.2 0x00BA88D0 PC1.1 0x00B64670 PC1.0 0x00B4A9F8 XB1.0 ? `NiTArray<NiPointer<NiTransformController> >::SetAt'::`2'::null. Name src: inferred
// Name & args src: Gamebryo 1.2.2.6. Locals src: OR PDB.
// FUNCTION PC1.2.1 0x006D7E90 XB1.2.1 0x8267F6A8 PC1.2 0x00974570 PC1.1 0x007781B0 PC1.0 0x00778420 XB1.0 ?.
template <>
void NiTArray<NiPointer<NiTransformController> >::SetAt(
    unsigned int uiIndex, const NiPointer<NiTransformController>& element)
{
    // Name src: EXE.
    // FUNCTION PC1.2.1 0x00A26860 XB1.2.1 ? PC1.2 0x00A278B0 PC1.1 0x009FA950 PC1.0 0x009E92E0 XB1.0 ?.
    static NiPointer<NiTransformController> tcmp;
    if (uiIndex >= m_usSize)
    {
        m_usSize = static_cast<unsigned short>(uiIndex + 1);
        if (element != tcmp)
            ++m_usESize;
    }
    else if (element != tcmp)
    {
        if (m_pBase[uiIndex] == tcmp)
            ++m_usESize;
    }
    else
    {
        if (m_pBase[uiIndex] != tcmp)
            --m_usESize;
    }
    m_pBase[uiIndex] = element;
}

// Name & args src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x006D8730 XB1.2.1 0x82680030 PC1.2 0x00974D00 PC1.1 0x00778A40 PC1.0 0x00778CB0 XB1.0 ?.
NiSequence* NiSequence::ConvertSequence(const NiStream& kStream,
    UInt32 uiIndex, const char* pcSequenceName)
{
    if (kStream.GetFileVersion() >= 0x04010003)
        return 0;
    if (uiIndex >= kStream.GetObjectCount())
        return 0;

    NiSequenceStreamHelper* pkContainer = static_cast<NiSequenceStreamHelper*>(
        NiObject::DynamicCast(&NiSequenceStreamHelper::ms_RTTI,
            kStream.GetObjectAt(uiIndex)));
    if (!pkContainer)
        return 0;

    if (!pcSequenceName)
        pcSequenceName = pkContainer->GetName();
    NiSequence* pkSequence = new NiSequence(pcSequenceName, 12, 12);
    pkSequence->SetTextKeyReference(0);

    for (UInt32 i = 0; i < pkContainer->GetExtraDataSize(); ++i)
    {
        NiTextKeyExtraData* pkTextKeys = static_cast<NiTextKeyExtraData*>(
            NiObject::DynamicCast(&NiTextKeyExtraData::ms_RTTI, pkContainer->GetExtraDataAt(static_cast<UInt16>(i))));
        if (pkTextKeys)
        {
            pkSequence->SetTextKeys(pkTextKeys);
            pkContainer->RemoveExtraDataAt(static_cast<UInt16>(i));
            break;
        }
    }

    NiPointer<NiTimeController> spTimeController = pkContainer->GetControllers();
    for (UInt32 i = 0; i < pkContainer->GetExtraDataSize(); ++i)
    {
        NiExtraData* pkExtra = pkContainer->GetExtraDataAt(static_cast<UInt16>(i));
        NiStringExtraData* pkStringData;
        if (!pkExtra)
            pkStringData = 0;
        else
        {
            bool bKind = pkExtra->IsKindOf(&NiStringExtraData::ms_RTTI);
            pkStringData = bKind ? static_cast<NiStringExtraData*>(pkExtra) : 0;
        }
        NiTimeController* pkController = spTimeController;
        NiTransformController* transform;
        if (!pkController)
            transform = 0;
        else
        {
            bool bKind = pkController->IsKindOf(&NiTransformController::ms_RTTI);
            transform = bKind ? static_cast<NiTransformController*>(pkController) : 0;
        }
        pkSequence->AddNameControllerPair(pkStringData->GetValue(), transform);

        NiPointer<NiTimeController> next = spTimeController->GetNext();
        spTimeController->SetNext(0);
        spTimeController = next;
    }
    pkContainer->RemoveAllExtraData();
    return pkSequence;
}

// Name & args src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x006D83A0 XB1.2.1 0x8267FC08 PC1.2 0x00974970 PC1.1 0x007786B0 PC1.0 0x00778920 XB1.0 ?.
UInt32 NiSequence::AddNameControllerPair(const char* pcName, NiTransformController* pkController)
{
    unsigned int uiIndex = m_kObjectName.GetSize();
    
    {
        unsigned int length = strlen(pcName) + 1;
        char* pcStoredName = new char[length];
        NiStrcpy(pcStoredName, length, pcName);

        m_kObjectName.SetAtGrow(uiIndex, pcStoredName);
    }
    m_kCtrl.SetAtGrow(uiIndex, pkController);

    return uiIndex;
}

// Name src: FNV PDB. Locals src: OR PDB.
// FUNCTION PC1.2.1 0x006D89F0 XB1.2.1 0x82680350 PC1.2 0x00974FC0 PC1.1 0x00778CF0 PC1.0 0x00778F60 XB1.0 ?.
NiPointer<NiSequence> NiSequence::CreateFromKFFile(const NiStream& stream,
    UInt32 index, const char* sequenceName)
{
    NiPointer<NiSequence> spSequence;
    if (stream.GetFileVersion() < 0x04010003)
        spSequence = ConvertSequence(stream, index, sequenceName);
    else
    {
        if (index >= stream.GetObjectCount())
            return 0;
        spSequence = static_cast<NiSequence*>(NiObject::DynamicCast(
            &ms_RTTI, stream.GetObjectAt(index)));
    }

    if (!spSequence)
        return 0;
    if (sequenceName)
        spSequence->SetName(sequenceName);
    return spSequence;
}

// Name & locals src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x006D8B50 XB1.2.1 0x826804A0 PC1.2 0x00975120 PC1.1 0x00778E40 PC1.0 0x007790B0 XB1.0 ?.
NiPointer<NiSequence> NiSequence::CreateFromKFFile(const char* fileName,
    UInt32 index, const char* sequenceName)
{
    NiStream kStream;
    if (!kStream.Load(fileName))
        return 0;
    return CreateFromKFFile(kStream, index, sequenceName);
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006D8510 XB1.2.1 0x8267FD98 PC1.2 0x00974AE0 PC1.1 0x00778830 PC1.0 0x00778AA0 XB1.0 ?.
void NiSequence::LoadBinary(NiStream& kStream)
{
    NiObject::LoadBinary(kStream);

    m_pcName = NULL;
    kStream.LoadCString(m_pcName);
    NiStreamLoadBinary(kStream, m_uiTextKeyReference);
    kStream.ReadLinkID();   // m_spTextKeys

    unsigned int uiNumKeys;
    NiStreamLoadBinary(kStream, uiNumKeys);
    m_kObjectName.SetSize(uiNumKeys);

    for (unsigned int ui = 0; ui < uiNumKeys; ui++)
    {
        char* pcKeyName = NULL;
        kStream.LoadCString(pcKeyName);

        m_kObjectName.SetAt(ui, pcKeyName);

        kStream.ReadLinkID();   // m_kCtrl[ui]
    }
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006D8610 XB1.2.1 0x8267FEE8 PC1.2 0x00974BE0 PC1.1 0x00778930 PC1.0 0x00778BA0 XB1.0 ?.
void NiSequence::LinkObject(NiStream& kStream)
{
    NiObject::LinkObject(kStream);
    
    m_spTextKeys = (NiTextKeyExtraData*) kStream.GetObjectFromLinkID();

    unsigned int uiSize = m_kObjectName.GetSize();
    m_kCtrl.SetSize(uiSize);
    for (unsigned int ui = 0; ui < uiSize; ui++)
    {
        m_kCtrl.SetAt(ui, 
            (NiTransformController*) kStream.GetObjectFromLinkID());
    }
}

// FUNCTION PC1.2.1 0x006D8710 XB1.2.1 0x8267FFE0 PC1.2 0x00974CE0 PC1.1 0x00778A20 PC1.0 0x00778C90 XB1.0 ?.

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006D84A0 XB1.2.1 0x8267FD48 PC1.2 0x00974A70 PC1.1 0x007787D0 PC1.0 0x00778A40 XB1.0 ?.
NiObject* NiSequence::CreateObject()
{
    return new NiSequence(NULL, 12, 12);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x0089D6F0 XB1.2.1 ? PC1.2 0x009744E0 PC1.1 0x00777F10 PC1.0 F0x0072AB50 XB1.0 ?.
bool NiSequence::IsEqual(NiObject* pkObject)
{
    return NiObject::IsEqual(pkObject);
}

// Name & args src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 F0x006E7270 XB1.2.1 ? PC1.2 F0x009741F0 PC1.1 F0x00774AF0 PC1.0 F0x0072AB40 XB1.0 ?.
bool NiSequence::RegisterStreamables(NiStream& kStream)
{
    return NiObject::RegisterStreamables(kStream);
}

// Name & args src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 F0x006E7260 XB1.2.1 ? PC1.2 F0x008FF610 PC1.1 F0x0079E6B0 PC1.0 F0x0068F0D0 XB1.0 ?.
void NiSequence::SaveBinary(NiStream& kStream)
{
    NiObject::SaveBinary(kStream);
}

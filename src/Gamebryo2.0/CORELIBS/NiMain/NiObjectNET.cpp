// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiMain/NiObjectNET.cpp).
#include <assert.h>
#include "Gamebryo2.0/CORELIBS/NiMain/NiCloningProcess.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiExtraData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiObjectNET.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStream.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiVertWeightsExtraData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiViewerStrings.h"
#include "Gamebryo2.0/CORELIBS/NiSystem/NiSystem.h"
#include "SDK/BSMemory/MemoryHeap.h"
#include <string.h>

// 1.0/1.1 guard extra data with the per-object critical section; 1.2 uses the static one.
#if OBLIVION_VERSION < OBLIVION_1_2_0214
#define EXTRA_DATA_CRIT m_kCriticalSection
#else
#define EXTRA_DATA_CRIT ExtraDataCrit
#endif

// INIT PC1.2.1 0x00A09920 XB1.2.1 ? PC1.2 0x00A05930 PC1.1 0x009DB780 PC1.0 0x009CA130 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3F584 XB1.2.1 0x82A85104 PC1.2 0x00BA4484 PC1.1 0x00B019C4 PC1.0 0x00AE7D44 XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(NiObjectNET, NiObject);

// FUNCTION PC1.2.1 0x006FFD30 XB1.2.1 0x825F5998 PC1.2 0x008CB5D0 PC1.1 0x006F1BF0 PC1.0 0x006F1DD0 XB1.0 ?.
NiObjectNET::NiObjectNET() :
    m_ppkExtra(NULL),
    m_usExtraDataSize(0),
    m_usMaxSize(0)
{
#if OBLIVION_VERSION >= OBLIVION_1_2_0214  // 1.0/1.1 rely on the initializer list alone
    m_ppkExtra = 0;
    m_usExtraDataSize = 0;
    m_usMaxSize = 0;
#endif
    m_pcName = 0;
}

// FUNCTION PC1.2.1 F0x00741370 XB1.2.1 ? PC1.2 F0x007D6FA0 PC1.1 0x006F2260 PC1.0 0x006F2440 XB1.0 ?.

// Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006FFD70 XB1.2.1 0x825F5A00 PC1.2 0x008CB610 PC1.1 0x006F1C40 PC1.0 0x006F1E20 XB1.0 ?.
NiObjectNET::~NiObjectNET()
{
    delete[] m_pcName;
    RemoveAllExtraData();
}

// Name & args src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x00700300 XB1.2.1 0x825F5AA0 PC1.2 0x008CBBF0 PC1.1 0x006F2280 PC1.0 0x006F2460 XB1.0 ?.
void NiObjectNET::CopyMembers(NiObjectNET* pkDest, NiCloningProcess& kCloning)
{
    NiObject::CopyMembers(pkDest, kCloning);

    if (kCloning.m_eCopyType == COPY_EXACT)
        pkDest->SetName(GetName());
    else if (kCloning.m_eCopyType == COPY_UNIQUE && GetName())
    {
        if (GetName())
        {
            int iQuantity = strlen(GetName()) + 2;
            char* pcNamePlus = NiAlloc(char, iQuantity);
            assert(pcNamePlus);
            NiStrcpy(pcNamePlus, iQuantity, GetName());
            pcNamePlus[iQuantity - 2] = kCloning.m_cAppendChar;
            pcNamePlus[iQuantity - 1] = 0;
            pkDest->SetName(pcNamePlus);
            NiFree(pcNamePlus);
        }
    }

#if OBLIVION_VERSION < OBLIVION_1_2_0214
    // 1.0/1.1: no extra-data lock around the clone loop.
    for (UInt16 i = 0; i < m_usExtraDataSize; ++i)
    {
        NiExtraData* pkExtra = m_ppkExtra[i];
        if (pkExtra && pkExtra->IsCloneable())
        {
            NiExtraData* pkNewExtra = static_cast<NiExtraData*>(
                pkExtra->CreateClone(kCloning));
            pkDest->AddExtraData(pkNewExtra);
        }
    }
#else
    if (m_usExtraDataSize)
    {
        EXTRA_DATA_CRIT.Lock();
        for (UInt16 i = 0; i < m_usExtraDataSize; ++i)
        {
            NiExtraData* pkExtra = m_ppkExtra[i];
            if (pkExtra && pkExtra->IsCloneable())
            {
                NiExtraData* pkNewExtra = static_cast<NiExtraData*>(
                    pkExtra->CreateClone(kCloning));
                pkDest->AddExtraData(pkNewExtra);
            }
        }
        EXTRA_DATA_CRIT.Unlock();
    }
#endif

    if (m_spControllers)
    {
        // The TimeController's CreateClone call will clone the entire list.
        pkDest->SetControllers(
            (NiTimeController*) m_spControllers->CreateClone(kCloning));
    }
}

// Name & args & locals src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x006FFE10 XB1.2.1 0x825F4C78 PC1.2 0x008CB6B0 PC1.1 0x006F1CE0 PC1.0 0x006F1EC0 XB1.0 ?.
void NiObjectNET::ProcessClone(NiCloningProcess& kCloning)
{
    NiObject::ProcessClone(kCloning);

    // Call process clone on the extra data.
    for (unsigned short i = 0; i < m_usExtraDataSize; i++)
    {
        NiExtraData* pkExtra = m_ppkExtra[i];
        if (pkExtra)
            pkExtra->ProcessClone(kCloning);
    }

    // Call process clone on the time controllers.
    if (m_spControllers)
        m_spControllers->ProcessClone(kCloning);
}

// Name & args src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x006FF420 XB1.2.1 0x825F4D08 PC1.2 0x008CACC0 PC1.1 0x006F1340 PC1.0 0x006F14D0 XB1.0 ?.
void NiObjectNET::SetName(const char* pcName)
{
    delete[] m_pcName;

    if (pcName)
    {
        size_t length = strlen(pcName) + 1;
        m_pcName = new char[length];
        NiStrcpy(m_pcName, length, pcName);
    }
    else
        m_pcName = 0;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006FFE60 XB1.2.1 0x825F5C50 PC1.2 0x008CB700 PC1.1 0x006F1D30 PC1.0 0x006F1F10 XB1.0 ?.
void NiObjectNET::PrependController(NiTimeController* pkControl)
{
    // add controller to front of list
    assert(pkControl);

    if (pkControl)
    {
        pkControl->SetNext(m_spControllers);
        m_spControllers = pkControl;
    }
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006FFFD0 XB1.2.1 ? PC1.2 0x008CB8C0 PC1.1 0x006F1F10 PC1.0 0x006F20F0 XB1.0 ?.
void NiObjectNET::RemoveAllControllers()
{
    m_spControllers = NULL;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006FFCE0 XB1.2.1 0x825F57C0 PC1.2 0x008CB580 PC1.1 0x006F1BA0 PC1.0 0x006F1D30 XB1.0 ?.
void NiObjectNET::LoadBinary(NiStream& kStream)
{
    NiObject::LoadBinary(kStream);

    kStream.LoadCString(m_pcName);

    if (kStream.GetFileVersion() < NiStream::GetVersion(5, 0, 0, 11))
    {
        kStream.ReadLinkID();   // Former m_spExtra, now stored in m_ppkExtra;
                                //    PostLink to resolve.
    }
    else
    {
        // Read ExtraData pointers.
        kStream.ReadMultipleLinkIDs();  // m_ppkExtra
    }

    kStream.ReadLinkID();   // m_spControllers
}

// Name & args src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x00700050 XB1.2.1 0x825F5830 PC1.2 0x008CB940 PC1.1 0x006F1F80 PC1.0 0x006F2160 XB1.0 ?.
void NiObjectNET::LinkObject(NiStream& kStream)
{
    NiObject::LinkObject(kStream);
    if (kStream.GetFileVersion() < 0x0500000B)
        m_pkLegacyExtra = static_cast<NiExtraData*>(kStream.GetObjectFromLinkID());
    else
    {
        UInt32 uiSize = kStream.GetNumberOfLinkIDs();
        SetExtraDataSize((UInt16)uiSize);
        for (UInt32 i = 0; i < uiSize; ++i)
        {
            NiExtraData* pkNewExtra = static_cast<NiExtraData*>(kStream.GetObjectFromLinkID());
            AddExtraData(pkNewExtra);
        }
    }
    m_spControllers = static_cast<NiTimeController*>(kStream.GetObjectFromLinkID());
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (int -> short; m_uiExtraDataSize -> m_usExtraDataSize).
// FUNCTION PC1.2.1 0x007000F0 XB1.2.1 0x825F58C8 PC1.2 0x008CB9E0 PC1.1 0x006F2020 PC1.0 0x006F2200 XB1.0 ?.
bool NiObjectNET::RegisterStreamables(NiStream& kStream)
{
    if (!NiObject::RegisterStreamables(kStream))
    {
        return false;
    }

// Register ExtraData.
    for (unsigned short i = 0; i < m_usExtraDataSize; i++)
    {
        NiExtraData* pkExtra = m_ppkExtra[i];
        if (pkExtra && pkExtra->IsStreamable())
        {
            pkExtra->RegisterStreamables(kStream);
        }
    }

    if (m_spControllers)
    {
        m_spControllers->RegisterStreamables(kStream);
    }

    return true;
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 2.3.0.1 (SaveFixedString -> SaveCString; m_kName -> m_pcName).
// FUNCTION PC1.2.1 0x00700460 XB1.2.1 0x825F5E20 PC1.2 0x008CBD50 PC1.1 0x006F23A0 PC1.0 0x006F2580 XB1.0 ?.
void NiObjectNET::SaveBinary(NiStream& kStream)
{
    NiObject::SaveBinary(kStream);

    kStream.SaveCString(m_pcName);

    // Save ExtraData. The extra data size streamed may not be the same as
    // what exists in memory if some of the extra data is not streamable.

    // Must remain an unsigned int for ReadMultipleLinkIDs to work
    unsigned int uiExtraDataSize = 0;
    for (unsigned short i = 0; i < m_usExtraDataSize; i++)
    {
        NiExtraData* pkExtra = m_ppkExtra[i];
        if (pkExtra->IsStreamable())
            ++uiExtraDataSize;
    }
    NiStreamSaveBinary(kStream, uiExtraDataSize);

    for (unsigned short j = 0; j < m_usExtraDataSize; j++)
    {
        NiExtraData* pkExtra = m_ppkExtra[j];
        if (pkExtra->IsStreamable())
            kStream.SaveLinkID(pkExtra);
    }

    // Ensure we save LinkID only for streamable NiTimeControllers
    NiTimeController* pkController = m_spControllers;
    while (pkController && !pkController->IsStreamable())
        pkController = pkController->GetNext();
    kStream.SaveLinkID(pkController);
}

// Name & args src: Gamebryo 1.2.2.6. Locals src: OR PDB.
// FUNCTION PC1.2.1 0x00700160 XB1.2.1 0x825F5F90 PC1.2 0x008CBA50 PC1.1 0x006F2080 PC1.0 0x006F2260 XB1.0 ?.
void NiObjectNET::PostLinkObject(NiStream& kStream)
{
    NiObject::PostLinkObject(kStream);
    if (kStream.GetFileVersion() < 0x0500000B && m_ppkExtra)
    {
        NiExtraData* pkExtra = reinterpret_cast<NiExtraData*>(m_ppkExtra);
        m_ppkExtra = 0;
        while (pkExtra)
        {
            NiExtraData* pkNextExtra = reinterpret_cast<NiExtraData*>(
                const_cast<char*>(pkExtra->GetName()));
            pkExtra->ClearName();
            AddExtraData(pkExtra);
            pkExtra = pkNextExtra;
        }
    }

    for (SInt32 i = 0; static_cast<UInt32>(i) < GetExtraDataSize(); ++i)
    {
        NiExtraData* pkExtra = GetExtraDataAt(static_cast<UInt16>(i));
        if (NiObject::IsExactKindOf(&NiVertWeightsExtraData::ms_RTTI, pkExtra))
        {
            RemoveExtraDataAt(static_cast<UInt16>(i));
            i = -1;
        }
    }
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (m_uiExtraDataSize -> m_usExtraDataSize; unsigned int -> UInt16; m_uiExtraDataSize -> m_usExtraDataSize).
// FUNCTION PC1.2.1 0x00700200 XB1.2.1 0x825F6088 PC1.2 0x008CBAF0 PC1.1 0x006F2150 PC1.0 0x006F2330 XB1.0 ?.
bool NiObjectNET::IsEqual(NiObject* pkObject)
{
    if (!NiObject::IsEqual(pkObject))
        return false;

    NiObjectNET* pkNET = (NiObjectNET*) pkObject;

    if ((m_pcName && !pkNET->m_pcName) || (!m_pcName && pkNET->m_pcName))
    {
        return false;
    }

    if (m_pcName)
    {
        if (strcmp(m_pcName, pkNET->m_pcName) != 0)
            return false;
    }

    if (m_usExtraDataSize != pkNET->GetExtraDataSize())
    {
        return false;
    }
    for (UInt16 i = 0; i < m_usExtraDataSize; i++)
    {
        if (!GetExtraDataAt(i)->IsEqual(pkNET->GetExtraDataAt(i)))
        {
            return false;
        }
    }

    // Test for controller equality.

    NiTimeController* pkControl0 = m_spControllers;
    NiTimeController* pkControl1 = pkNET->m_spControllers;

    unsigned int uiControlCount0 = pkControl0 ? pkControl0->ItemsInList() : 0;
    unsigned int uiControlCount1 = pkControl1 ? pkControl1->ItemsInList() : 0;
    if (uiControlCount0 != uiControlCount1)
        return false;

    while (pkControl0 && pkControl1)
    {
        if (!pkControl0->IsEqual(pkControl1))
            return false;

        pkControl0 = pkControl0->GetNext();
        pkControl1 = pkControl1->GetNext();
    }

    return true;
}

// Name src: EXE. Args src: OR PDB.
// FUNCTION PC1.2.1 0x00700540 XB1.2.1 0x825F6210 PC1.2 0x008CBE30 PC1.1 0x006F2470 PC1.0 0x006F2650 XB1.0 ?.
void NiObjectNET::GetViewerStrings(NiViewerStringsArray* pkStrings)
{
    NiObject::GetViewerStrings(pkStrings);
    pkStrings->Add(NiGetViewerString(ms_RTTI.GetName()));
    pkStrings->Add(NiGetViewerString("m_pcName", m_pcName));
}

// Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
// FUNCTION PC1.2.1 0x0075FA90 XB1.2.1 0x825B4748 PC1.2 0x0089CD80 PC1.1 0x00470EF0 PC1.0 0x006FF250 XB1.0 ?.

// Name & args src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x006FF570 XB1.2.1 0x825F4EC0 PC1.2 0x008CAE10 PC1.1 0x006F1470 PC1.0 0x006F1600 XB1.0 ?.
bool NiObjectNET::InsertExtraData(NiExtraData* pkExtra)
{
    if (!pkExtra)
        return false;
    pkExtra->IncRefCount();
    EXTRA_DATA_CRIT.Lock();
    if (m_usMaxSize < 1)
    {
        m_usMaxSize = 1;
        m_usExtraDataSize = 1;
        m_ppkExtra = new NiExtraData*[m_usMaxSize];
        m_ppkExtra[0] = pkExtra;
        EXTRA_DATA_CRIT.Unlock();
        return true;
    }
    if (m_usExtraDataSize == m_usMaxSize)
    {
        m_usMaxSize = 2 * m_usMaxSize + 1;
        NiExtraData** ppkNewExtra = new NiExtraData*[m_usMaxSize];
#if OBLIVION_VERSION < OBLIVION_1_2_0214
        NiMemcpy(ppkNewExtra, m_usMaxSize * sizeof(NiExtraData*), m_ppkExtra,
            m_usExtraDataSize * sizeof(NiExtraData*));
#else
        memcpy(ppkNewExtra, m_ppkExtra, m_usExtraDataSize * sizeof(NiExtraData*));
#endif
        delete[] m_ppkExtra;
        m_ppkExtra = ppkNewExtra;
    }
    m_ppkExtra[m_usExtraDataSize] = pkExtra;
    ++m_usExtraDataSize;
    for (UInt16 i = m_usExtraDataSize; i < m_usMaxSize; ++i)
        m_ppkExtra[i] = 0;
    UInt16 index = m_usExtraDataSize - 1;
    while (index > 0)
    {
        int iCompare = strcmp(m_ppkExtra[index - 1]->GetName(), m_ppkExtra[index]->GetName());
        if (iCompare == 0)
        {
            DeleteExtraData(index);
            EXTRA_DATA_CRIT.Unlock();
            return false;
        }
        if (iCompare > 0)
        {
            NiExtraData* pkTmpED = m_ppkExtra[index - 1];
            m_ppkExtra[index - 1] = m_ppkExtra[index];
            m_ppkExtra[index] = pkTmpED;
            --index;
        }
        else
            break;
    }
    EXTRA_DATA_CRIT.Unlock();
    return true;
}

// Name & locals src: Gamebryo 1.2.2.6. Args src: OR PDB.
// FUNCTION PC1.2.1 0x006FF480 XB1.2.1 0x825F4D88 PC1.2 0x008CAD20 PC1.1 0x006F13C0 PC1.0 0x006F1550 XB1.0 ?.
void NiObjectNET::DeleteExtraData(UInt16 usExtraDataIndex)
{
    EXTRA_DATA_CRIT.Lock();
    if (usExtraDataIndex >= m_usExtraDataSize)
    {
        EXTRA_DATA_CRIT.Unlock();
        return;
    }
    if (m_ppkExtra[usExtraDataIndex])
        m_ppkExtra[usExtraDataIndex]->DecRefCount();
    for (UInt16 i = usExtraDataIndex; i < m_usExtraDataSize - 1; ++i)
        m_ppkExtra[i] = m_ppkExtra[i + 1];
    --m_usExtraDataSize;
    m_ppkExtra[m_usExtraDataSize] = 0;
    EXTRA_DATA_CRIT.Unlock();
}

// Name & locals src: Gamebryo 1.2.2.6. Args src: OR PDB.
// FUNCTION PC1.2.1 0x006FF760 XB1.2.1 0x825F5108 PC1.2 0x008CB000 PC1.1 0x006F1630 PC1.0 0x006F17C0 XB1.0 ?.
bool NiObjectNET::SetExtraDataSize(UInt16 usSize)
{
    if (!usSize)
        return false;
    EXTRA_DATA_CRIT.Lock();
    if (m_usMaxSize == 0)
    {
        m_usMaxSize = usSize;
        m_ppkExtra = new NiExtraData*[m_usMaxSize];
        m_usExtraDataSize = 0;
    }
    else
    {
        m_usMaxSize = usSize;
        NiExtraData** ppkNewExtra = new NiExtraData*[m_usMaxSize];
#if OBLIVION_VERSION < OBLIVION_1_2_0214
        NiMemcpy(ppkNewExtra, m_usMaxSize * sizeof(NiExtraData*), m_ppkExtra,
            m_usExtraDataSize * sizeof(NiExtraData*));
#else
        memcpy(ppkNewExtra, m_ppkExtra, m_usExtraDataSize * sizeof(NiExtraData*));
#endif
        delete[] m_ppkExtra;
        m_ppkExtra = ppkNewExtra;
    }
    EXTRA_DATA_CRIT.Unlock();
    return true;
}

// Name & args & locals src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x006FF820 XB1.2.1 0x825F51D0 PC1.2 0x008CB0C0 PC1.1 0x006F1700 PC1.0 0x006F1890 XB1.0 ?.
bool NiObjectNET::AddExtraData(const char* pcKey, NiExtraData* pkExtra)
{
    if (!pcKey)
        return false;
#if OBLIVION_VERSION < OBLIVION_1_2_0214 || defined(XENON)
    if (!pkExtra)
        return false;
    if (!pkExtra->GetName())
        pkExtra->SetName(pcKey);
    else if (strcmp(pcKey, pkExtra->GetName()) != 0)
        return false;
    return InsertExtraData(pkExtra);
#else
    if (pkExtra)
    {
        if (!pkExtra->GetName())
        {
            pkExtra->SetName(pcKey);
            return InsertExtraData(pkExtra);
        }
        if (strcmp(pcKey, pkExtra->GetName()) == 0)
            return InsertExtraData(pkExtra);
    }
    return false;
#endif
}

// Name & args src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x006FF8A0 XB1.2.1 0x825F5280 PC1.2 0x008CB140 PC1.1 0x006F1790 PC1.0 0x006F1920 XB1.0 ?.
bool NiObjectNET::AddExtraData(NiExtraData* pkExtra)
{
    if (!pkExtra)
        return false;
    if (!pkExtra->GetName())
    {
        const char* pcRTTI = pkExtra->GetRTTI()->GetName();
        if (pcRTTI && strlen(pcRTTI) > 0)
        {
            char pcSuffix[6];
            NiSprintf(pcSuffix, sizeof(pcSuffix), "ED%03d", m_usExtraDataSize);
            const char* pcSubstr = strstr(pcRTTI, "ExtraData");
            size_t prefixLength = 0;
            if (pcSubstr > pcRTTI)
                prefixLength = pcSubstr - pcRTTI;
            size_t uiStrLength = strlen(pcSuffix) + prefixLength + 1;
            char* pcGeneratedKey = new char[uiStrLength];
            NiStrncpy(pcGeneratedKey, uiStrLength, pcRTTI, prefixLength);
            pcGeneratedKey[prefixLength] = 0;
            NiStrcat(pcGeneratedKey, uiStrLength, pcSuffix);
            pkExtra->SetName(pcGeneratedKey);
            delete[] pcGeneratedKey;
        }
    }
    return InsertExtraData(pkExtra);
}

// Name & args src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x006FF9C0 XB1.2.1 0x825F53C8 PC1.2 0x008CB260 PC1.1 0x006F1880 PC1.0 0x006F1A10 XB1.0 ?.
NiExtraData* NiObjectNET::GetExtraData(const char* pcKey) const
{
    if (!pcKey)
        return 0;
    if (!m_usExtraDataSize)
        return 0;  // fast path: the draw path asks every geometry for "__NDL_SCMData", most have no extra data
    EXTRA_DATA_CRIT.Lock();
    SInt16 sBottom = 0;
    SInt16 sTop = m_usExtraDataSize - 1;
    while (sBottom <= sTop)
    {
        SInt16 sMiddle = (sBottom + sTop) >> 1;
        int iCompare = strcmp(pcKey, m_ppkExtra[sMiddle]->GetName());
        if (iCompare == 0)
        {
            EXTRA_DATA_CRIT.Unlock();
            return m_ppkExtra[sMiddle];
        }
        if (iCompare > 0)
            sBottom = sMiddle + 1;
        else
            sTop = sMiddle - 1;
    }
    EXTRA_DATA_CRIT.Unlock();
    return 0;
}

// Name & args src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x006FFAC0 XB1.2.1 0x825F5508 PC1.2 0x008CB360 PC1.1 0x006F1990 PC1.0 0x006F1B20 XB1.0 ?.
bool NiObjectNET::RemoveExtraData(const char* pcKey)
{
    if (m_usExtraDataSize == 0)
        return false;
    EXTRA_DATA_CRIT.Lock();
    if (!pcKey)
    {
        EXTRA_DATA_CRIT.Unlock();
        return false;
    }
    SInt16 sBottom = 0;
    SInt16 sTop = m_usExtraDataSize - 1;
    while (sBottom <= sTop)
    {
        SInt16 sMiddle = (sBottom + sTop) >> 1;
        int iCompare = strcmp(pcKey, m_ppkExtra[sMiddle]->GetName());
        if (iCompare == 0)
        {
            DeleteExtraData(sMiddle);
            EXTRA_DATA_CRIT.Unlock();
            return true;
        }
        if (iCompare > 0)
            sBottom = sMiddle + 1;
        else
            sTop = sMiddle - 1;
    }
    EXTRA_DATA_CRIT.Unlock();
    return false;
}

// Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
// FUNCTION PC1.2.1 0x006FFBE0 XB1.2.1 0x825F5658 PC1.2 0x008CB480 PC1.1 0x006F1AC0 PC1.0 0x006F1C50 XB1.0 ?.
bool NiObjectNET::RemoveExtraDataAt(UInt16 usExtraDataIndex)
{
    EXTRA_DATA_CRIT.Lock();
    if (usExtraDataIndex < m_usExtraDataSize)
    {
        DeleteExtraData(usExtraDataIndex);
        EXTRA_DATA_CRIT.Unlock();
        return true;
    }
    EXTRA_DATA_CRIT.Unlock();
    return false;
}

// Name & locals src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x006FFC60 XB1.2.1 0x825F5700 PC1.2 0x008CB500 PC1.1 0x006F1B30 PC1.0 0x006F1CC0 XB1.0 ?.
void NiObjectNET::RemoveAllExtraData()
{
    EXTRA_DATA_CRIT.Lock();
    for (SInt16 i = m_usExtraDataSize - 1; i >= 0; --i)
        DeleteExtraData(i);
    delete[] m_ppkExtra;
    m_ppkExtra = 0;
    m_usMaxSize = 0;
    m_usExtraDataSize = 0;
    EXTRA_DATA_CRIT.Unlock();
}

// Name & args & locals src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x006FFE90 XB1.2.1 0x825F5CA8 PC1.2 0x008CB780 PC1.1 0x006F1DB0 PC1.0 0x006F1F90 XB1.0 ?.
void NiObjectNET::RemoveController(NiTimeController* pkControl)
{
    if (!pkControl || !m_spControllers)
        return;

    if (m_spControllers.GetPointer() == pkControl)
    {
        NiPointer<NiTimeController> spSave = pkControl;
        m_spControllers = pkControl->GetNext();
        pkControl->SetNext(0);
        return;
    }

    NiTimeController* pkPrev = m_spControllers;
    NiTimeController* pkCurr = pkPrev->GetNext();
    while (pkCurr && pkCurr != pkControl)
    {
        pkPrev = pkCurr;
        pkCurr = pkCurr->GetNext();
    }
    if (pkCurr)
    {
                // Found the control; remove it.
        NiPointer<NiTimeController> spSave = pkControl;
        pkPrev->SetNext(pkControl->GetNext());
                pkControl->SetNext(NULL);

#ifdef _DEBUG
                // At this point if the reference count on pControl is 1,
                // when this function returns, spSave will destruct and
                // decrement the reference count on pControl to 0, causing
                // it to be deleted.
                if (pkControl->GetRefCount() == 1)
                    ((void)0);
#endif
    }
}


// FUNCTION PC1.2.1 0x004C4B90 XB1.2.1 0x821FF000 PC1.2 0x004C4BA0 PC1.1 0x004BC410 PC1.0 0x004BC5E0 XB1.0 ?.

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (restructured).
// FUNCTION PC1.2.1 0x00478300 XB1.2.1 0x825F57A8 PC1.2 0x008CB730 PC1.1 F0x0055EE90 PC1.0 0x00470FB0 XB1.0 ?.
void NiObjectNET::SetControllers(NiTimeController* pkControl)
{
#ifdef _DEBUG
    if (m_spControllers)
    {
        if (m_spControllers->GetRefCount() == 1)
        {
            ((void)0);
        }
    }
#endif
    m_spControllers = pkControl;
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00700010 XB1.2.1 0x825F5DB0 PC1.2 0x008CB900 PC1.1 0x006F1F40 PC1.0 0x006F2120 XB1.0 ?.
NiTimeController* NiObjectNET::GetController(const NiRTTI* pkRTTI) const
{
    NiTimeController* pkCtrl;
    
    for (pkCtrl = m_spControllers; pkCtrl != NULL; pkCtrl = pkCtrl->GetNext())
    {
        if (pkCtrl->IsKindOf(pkRTTI))
        {
            return pkCtrl;
        }
    }

    return NULL;
}

// GLOBAL PC1.2.1 0x00B3F580 XB1.2.1 ? PC1.2 0x00BA4480 PC1.1 0x00B019C0 PC1.0 0x00AE7D40 XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiObjectNET::CopyType NiObjectNET::ms_eCopyType = NiObjectNET::COPY_NONE;
// GLOBAL PC1.2.1 0x00B25648 XB1.2.1 ? PC1.2 0x00B2C2B8 PC1.1 0x00AE4D6C PC1.0 0x00ACF75C XB1.0 ?. Name src: Gamebryo 1.2.2.6
char NiObjectNET::ms_cAppendCharacter = '$';

#if OBLIVION_VERSION >= OBLIVION_1_2_0214 // 1.2 addition: 1.0/1.1 use the per-object m_kCriticalSection
// INIT PC1.2.1 0x00A09940 XB1.2.1 ? PC1.2 0x00A05950 PC1.1 - PC1.0 - XB1.0 ?.
// DEST PC1.2.1 0x00A26940 XB1.2.1 ? PC1.2 0x00A271C0 PC1.1 - PC1.0 - XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3F600 XB1.2.1 ? PC1.2 0x00BA4500 PC1.1 - PC1.0 - XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiCriticalSection NiObjectNET::ExtraDataCrit;
#endif

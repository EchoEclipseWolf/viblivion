// File src: inferred.
#include "Gamebryo2.0/CORELIBS/NiMain/NiSmartPointer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTList.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTPointerAllocator.h"
#include "Oblivion/Interface/DebugText.h"
#include "Oblivion/Interface/InterfaceManager.h"
#include "Oblivion/Profile/ProfileEntry.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "TESShared/Havok/XBlendSettings.h"
#include "TESShared/Settings/XRegSetting.h"
#include "TESShared/Settings/XINISetting.h"
#include "TESShared/Settings/Setting.h"

// ---- settings this TU defines (initializer order) ----
// INIT PC1.2.1 0x00A00190 XB1.2.1 ? PC1.2 0x009FFEB0 PC1.1 0x009D9190 PC1.0 0x009C7B40 XB1.0 ?.
// DEST PC1.2.1 0x00A267A0 XB1.2.1 ? PC1.2 0x00A264C0 PC1.1 0x009FA410 PC1.0 0x009E8DA0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B23C60 XB1.2.1 ? PC1.2 0x00B23C60 PC1.1 0x00B00580 PC1.0 0x00AE68E8 XB1.0 ?. Name src: EXE
SettingT<INISettingCollection> ini_bEnableProfile_General("bEnableProfile:General", false);

// FUNCTION PC1.2.1 0x006B9CF0 XB1.2.1 ? PC1.2 0x006B9720 PC1.1 0x006A0B60 PC1.0 0x006A0A20 XB1.0 ?.

// FUNCTION PC1.2.1 0x006B95E0 XB1.2.1 ? PC1.2 0x006B8FC0 PC1.1 0x006A0280 PC1.0 0x006A0260 XB1.0 ?.
template class NiTListBase<NiTPointerAllocator<unsigned int>,NiPointer<AverageEntry> >;

// FUNCTION PC1.2.1 0x006B95F0 XB1.2.1 ? PC1.2 0x006B8FD0 PC1.1 0x006A0290 PC1.0 0x006A0270 XB1.0 ?.
template class NiTListBase<NiTPointerAllocator<unsigned int >, NiPointer<AverageEntry > >;

// FUNCTION PC1.2.1 0x006B96D0 XB1.2.1 ? PC1.2 F0x006B90F0 PC1.1 0x006A0300 PC1.0 0x006A0400 XB1.0 ?.

// FUNCTION PC1.2.1 0x006B9660 XB1.2.1 ? PC1.2 0x006B9040 PC1.1 0x006A02B0 PC1.0 0x006A0290 XB1.0 ?.
template NiTPointerListBase<NiTPointerAllocator<UInt32>, NiPointer<AverageEntry> >::~NiTPointerListBase();

// FUNCTION PC1.2.1 0x006B9BD0 XB1.2.1 ? PC1.2 0x006B9600 PC1.1 0x006A0750 PC1.0 0x006A0610 XB1.0 ?.
AverageEntry::AverageEntry(const char* apName, const AverageEntry* apParent)
{
    sectionName.Set(apName, 0);
    pParent = apParent;
    time = 0;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x006B9B40 XB1.2.1 ? PC1.2 0x006B9570 PC1.1 0x006A04E0 PC1.0 0x006A0380 XB1.0 ?.
void AverageEntry::AddChild(AverageEntry* apChild)
{
    children.AddTail(apChild);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x006B9610 XB1.2.1 ? PC1.2 0x006B8FF0 PC1.1 0x006A0320 PC1.0 0x006A02E0 XB1.0 ?.
void AverageEntry::Divide(UInt32 auiCount)
{
    time /= auiCount;
    for (NiTListItem<NiPointer<AverageEntry> >* pNode = children.m_pkHead; pNode; pNode = pNode->m_pkNext)
        pNode->m_element->Divide(auiCount);
}

// Name src: inferred.
// FUNCTION PC1.2.1 0x006B9640 XB1.2.1 ? PC1.2 0x006B9020 PC1.1 0x006A0260 PC1.0 0x006A0240 XB1.0 ?.
int AverageEntry::Compare(const void* apA, const void* apB)
{
    return (*(AverageEntry**)apB)->time - (*(AverageEntry**)apA)->time;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x006B96F0 XB1.2.1 ? PC1.2 0x006B9120 PC1.1 0x006A0350 PC1.0 0x006A0310 XB1.0 ?.
SInt32 AverageEntry::GetChildIdx(const char* apName)
{
    NiTListItem<NiPointer<AverageEntry> >* pNode = children.m_pkHead;
    UInt32 uiCount = children.m_uiCount;
    for (UInt32 i = 0; i < uiCount; i++)
    {
        if (!strcmp(pNode->m_element->sectionName.m_data, apName))
            return i;
        pNode = pNode->m_pkNext;
    }
    return -1;
}

// Element at an index of a list, walking from the head.
// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
template <class T>
static inline const T& ListGetAt(const NiTListBase<NiTPointerAllocator<UInt32>, T>& arList, UInt32 auiIndex)
{
    NiTListItem<T>* pNode = arList.m_pkHead;
    for (UInt32 j = 0; j < auiIndex; j++)
        pNode = pNode ? pNode->m_pkNext : 0;
    return pNode->m_element;
}

// Name src: inferred.
// FUNCTION PC1.2.1 0x006B9D10 XB1.2.1 ? PC1.2 0x006B9740 PC1.1 0x006A07E0 PC1.0 0x006A06A0 XB1.0 ?.
void AverageEntry::Accumulate(ProfileEntry* apEntry)
{
    time += apEntry->GetTime();
    for (UInt32 i = 0; i < apEntry->children.m_uiCount; i++)
    {
        ProfileEntry* pChild = ListGetAt(apEntry->children, i);
        SInt32 iIndex = GetChildIdx(pChild->sectionName.String());
        AverageEntry* pAverage;
        if (iIndex == -1)
        {
            pAverage = new AverageEntry(pChild->sectionName.String(), this);
            AddChild(pAverage);
        }
        else
            pAverage = ListGetAt(children, iIndex);
        pAverage->Accumulate(pChild);
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x006B9E10 XB1.2.1 ? PC1.2 0x006B9840 PC1.1 0x006A0A90 PC1.0 0x006A0950 XB1.0 ?.
void AverageEntry::CreateOtherEntry()
{
    if (children.GetSize() > 0)
    {
        UInt32 uiRemaining = time;
        for (NiTListItem<NiPointer<AverageEntry> >* pNode = children.m_pkHead; pNode; pNode = pNode->m_pkNext)
        {
            uiRemaining -= pNode->m_element->time;
            pNode->m_element->CreateOtherEntry();
        }
        NiPointer<AverageEntry> spOther = new AverageEntry("Other", this);
        spOther->time = uiRemaining;
        AddChild(spOther);
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x006B9930 XB1.2.1 ? PC1.2 0x006B9360 PC1.1 0x006A0560 PC1.0 0x006A0420 XB1.0 ?.
void AverageEntry::SortChildren()
{
    UInt32 uiCount = children.m_uiCount;
    if (uiCount > 1)
    {
        AverageEntry** ppArray = new AverageEntry*[uiCount];
        UInt32 j = 0;
        for (NiTListItem<NiPointer<AverageEntry> >* pNode = children.m_pkHead; pNode; pNode = pNode->m_pkNext)
            ppArray[j++] = pNode->m_element;
        qsort(ppArray, uiCount, sizeof(AverageEntry*), Compare);
        NiTPointerList<NiPointer<AverageEntry> > kSorted;
        for (UInt32 i = 0; i < uiCount; i++)
            kSorted.AddHead(ppArray[i]);
        delete ppArray;
        children.RemoveAll();
        for (NiTListItem<NiPointer<AverageEntry> >* pNode = kSorted.m_pkHead; pNode; pNode = pNode->m_pkNext)
        {
            AverageEntry* pEntry = pNode->m_element;
            children.AddHead(pEntry);
        }
    }
    for (NiTListItem<NiPointer<AverageEntry> >* pNode = children.m_pkHead; pNode; pNode = pNode->m_pkNext)
        pNode->m_element->SortChildren();
}

class INISettingCollection;

// The last 60 frame profiles and their averaged tree.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x006B9750 XB1.2.1 ? PC1.2 0x006B9180 PC1.1 0x006A08E0 PC1.0 0x006A07A0 XB1.0 ?.
void AverageEntry::Print(SInt32& aiY, SInt32 aiLineHeight, UInt32 auiTotal, const char* apPrefix) const
{
    BSStringT<char> kPrefix(apPrefix);
    char acBuffer[0x100];
    sprintf(acBuffer, "%s%s", apPrefix, sectionName.String());
    Interface::Print(acBuffer, 0.0f, (float)aiY, 1, -1);
    sprintf(acBuffer, "%u", GetTime() / 100);
#if OBLIVION_VERSION >= OBLIVION_1_2_0214
    Interface::Print(acBuffer, (float)(InterfaceManager::GetScreenWidth() * 80.0f / 100.0f), (float)aiY, 1, -1);
    sprintf(acBuffer, "%u", GetTime() * 100 / auiTotal);
    Interface::Print(acBuffer, (float)(InterfaceManager::GetScreenWidth() * 95.0f / 100.0f), (float)aiY, 1, -1);
#else
    // 1.0/1.1 scale the columns by a float 0.01 (two fmul dword)
    Interface::Print(acBuffer, (float)((InterfaceManager::GetScreenWidth() * 80.0f) * 0.01f), (float)aiY, 1, -1);
    sprintf(acBuffer, "%u", GetTime() * 100 / auiTotal);
    Interface::Print(acBuffer, (float)((InterfaceManager::GetScreenWidth() * 95.0f) * 0.01f), (float)aiY, 1, -1);
#endif
    aiY += aiLineHeight;
    kPrefix.operator+=("  ");
    for (NiTListItem<NiPointer<AverageEntry> >* pNode = children.m_pkHead; pNode; pNode = pNode->m_pkNext)
    {
        if (pNode->m_element->time > auiTotal / 100)
            pNode->m_element->Print(aiY, aiLineHeight, auiTotal, kPrefix.m_data);
    }
}

// FUNCTION PC1.2.1 0x006B9C70 XB1.2.1 ? PC1.2 0x006B96A0 PC1.1 0x006A0B80 PC1.0 0x006A0A40 XB1.0 ?.
void EmitAverageEntryDtor(AverageEntry* p) { p->AverageEntry::~AverageEntry(); }

// FUNCTION PC1.2.1 0x006B96C0 XB1.2.1 ? PC1.2 0x006B9110 PC1.1 F0x006A02B0 PC1.0 F0x006A0290 XB1.0 ?.



extern SettingT<INISettingCollection> ini_bEnableProfile_General;

// Type location src: inferred.
// CLASS ProfileAverager. Name src: inferred
struct ProfileAverager
{
    // Rebuilds the averaged tree from the stored frames.
    // Name src: inferred.
    // FUNCTION PC1.2.1 0x006B9520 XB1.2.1 ? PC1.2 0x006B8F00 PC1.1 0x006A0170 PC1.0 0x006A0150 XB1.0 ?.
    void BuildAverageTree();

    UInt32 pad00;                                       // 00. Name src: inferred
    NiPointer<AverageEntry> spRoot;                     // 04. Name src: inferred
    ProfileEntry* apFrames[60];                         // 08. Name src: inferred
};

// Name src: inferred.
// FUNCTION PC1.2.1 0x006B9520 XB1.2.1 ? PC1.2 0x006B8F00 PC1.1 0x006A0170 PC1.0 0x006A0150 XB1.0 ?.
void ProfileAverager::BuildAverageTree()
{
    if (!ini_bEnableProfile_General.uValue.b)
        return;
    spRoot = new AverageEntry("Root", 0);
    UInt32 i = 0;
    while (i < 60)
    {
        if (apFrames[i])
            spRoot->Accumulate(apFrames[i]);
        i++;
    }
    if (i == 60)
        spRoot->Divide(60);
    spRoot->SortChildren();
    spRoot->CreateOtherEntry();
}

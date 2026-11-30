// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/FaceGen/BSFaceGenKeyframe.cpp).
#include "Gamebryo2.0/CORELIBS/NiMain/NiTList.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTPointerAllocator.h"
#include <math.h>
#include "SDK/BSMemory/MemoryHeap.h"
#include <string.h>
#include "TESShared/FaceGen/BSFaceGenAnimationData.h"
#include "TESShared/FaceGen/BSFaceGenKeyframe.h"
#include "TESShared/Settings/Setting.h"
#include "BSHavok/bhkMouseSpringAction.h"

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0054E560 XB1.2.1 0x822A3378 PC1.2 0x0054E6A0 PC1.1 0x00541E60 PC1.0 0x00542530 XB1.0 ?.
bool BSFaceGenKeyframe::SetType(BS_FACEGEN_MORPH_TYPE aeType)
{
    if (aeType != eType)
    {
        this->eType = aeType;
        return true;
    }
    return false;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0054E970 XB1.2.1 0x822A4838 PC1.2 0x0054EAB0 PC1.1 0x00541E40 PC1.0 0x00542510 XB1.0 ?.
float BSFaceGenKeyframe::GetTime() const
{
    return fTime;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0054E580 XB1.2.1 0x822A33A0 PC1.2 0x0054E6C0 PC1.1 0x00541E80 PC1.0 0x00542550 XB1.0 ?.
bool BSFaceGenKeyframe::SetTime(float afTime)
{
    if (afTime != fTime)
    {
        this->fTime = afTime;
        return true;
    }
    return false;
}

#include "Gamebryo2.0/CORELIBS/NiMain/NiAlphaProperty.h"
#include "TESShared/FaceGen/BSFaceGenManager.h"

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0054E980 XB1.2.1 ? PC1.2 0x0054EAC0 PC1.1 0x00541DE0 PC1.0 0x005424B0 XB1.0 ?.
float BSFaceGenAnimationData::GetExpressionTargetChangePerSec()
{
    return fExpressionChangePerSec.uValue.f > 0.0f ? fExpressionChangePerSec.uValue.f : 0.0f;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0054E9B0 XB1.2.1 ? PC1.2 0x0054EAF0 PC1.1 0x00541E10 PC1.0 0x005424E0 XB1.0 ?.
float BSFaceGenAnimationData::GetExpressionStrengthAddPerSec()
{
    return fExpressionStrengthAdd.uValue.f > 0.0f ? fExpressionStrengthAdd.uValue.f : 0.0f;
}

// Args src: OR PDB.
// FUNCTION PC1.2.1 0x0054E550 XB1.2.1 ? PC1.2 0x0054E690 PC1.1 0x00541E50 PC1.0 0x00542520 XB1.0 ?.
// FUNCTION PC1.2.1 0x0054EA00 XB1.2.1 0x822A33C0 PC1.2 0x0054EB40 PC1.1 0x00542580 PC1.0 0x00542C50 XB1.0 ?.
BSFaceGenKeyframeMultiple::BSFaceGenKeyframeMultiple(BS_FACEGEN_MORPH_TYPE aeType, UInt32 aiNumQuantities)
    : BSFaceGenKeyframe(aeType), pQuantities(0), iNumQuantities(0)
{
    ResetQuantityArray(aiNumQuantities, true);
}

// Args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0054EAA0 XB1.2.1 0x822A34A0 PC1.2 0x0054EBE0 PC1.1 0x00542600 PC1.0 0x00542CD0 XB1.0 ?.
BSFaceGenKeyframeMultiple::BSFaceGenKeyframeMultiple(
    const BSFaceGenKeyframeMultiple& aOther)
    : BSFaceGenKeyframe(aOther)
{
    SetType((BS_FACEGEN_MORPH_TYPE)aOther.GetType());
    SetTime(aOther.GetTime());
    pQuantities = 0;
    iNumQuantities = 0;
    ResetQuantityArray(aOther.GetNumQuantities(), true);
    for (UInt32 i = 0; i < this->iNumQuantities; ++i)
        SetQuantity(i, const_cast<BSFaceGenKeyframeMultiple&>(aOther).GetQuantity(i));
}

// FUNCTION PC1.2.1 0x0054EBA0 XB1.2.1 0x822A35B8 PC1.2 0x0054ECE0 PC1.1 0x005426D0 PC1.0 0x00542DA0 XB1.0 ?.
BSFaceGenKeyframeMultiple::~BSFaceGenKeyframeMultiple()
{
    if (iNumQuantities != 0)
    {
        if (pQuantities)
        {
            FormHeap_Free(this->pQuantities);
            pQuantities = 0;
        }
        this->iNumQuantities = 0;
    }
    if (iNumQuantities > 0)
        BSFaceGenManager::ResetQuantityArray(pQuantities, iNumQuantities, true);
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0054F350 XB1.2.1 0x822A3608 PC1.2 0x0054F490 PC1.1 0x00542AA0 PC1.0 0x00543170 XB1.0 ?.
bool BSFaceGenKeyframeMultiple::AddToList(NiTPointerList<BSFaceGenKeyframe*>* apList) const
{
    if (!apList)
        return false;
    if (GetTime() < 0.0f)
        return false;
    if (apList->GetSize())
    {
        BSFaceGenKeyframe* ptail = apList->GetTail();
        if (!ptail || !ptail->IsMultiple() || ptail->GetType() != GetType())
            return false;
    }
    BSFaceGenKeyframe* padd = new BSFaceGenKeyframeMultiple(*this);
    apList->AddTail(padd);
    return true;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0054EE30 XB1.2.1 0x822A39E8 PC1.2 0x0054EF70 PC1.1 0x00542750 PC1.0 0x00542E20 XB1.0 ?.
bool BSFaceGenKeyframeMultiple::MergeMorphDataFrom(BSFaceGenKeyframe* apSource1,
    BSFaceGenKeyframe* apSource2, float afBlend)
{
    apSource1 = (apSource1 && apSource1->IsMultiple()) ? apSource1 : 0;
    apSource2 = (apSource2 && apSource2->IsMultiple()) ? apSource2 : 0;
    bool bdelete1 = false;
    bool bdelete2 = false;
    bool bchanged = false;
    if (apSource1 && apSource2)
    {
        if (apSource1 == apSource2)
            return false;
        UInt32 uiType2 = apSource2->GetType();
        if (apSource1->GetType() == uiType2)
        {
            BSFaceGenKeyframeMultiple* psource1 =
                static_cast<BSFaceGenKeyframeMultiple*>(apSource1);
            BSFaceGenKeyframeMultiple* psource2 =
                static_cast<BSFaceGenKeyframeMultiple*>(apSource2);
            if (psource1 == this)
            {
                psource1 = new BSFaceGenKeyframeMultiple(*this);
                bdelete1 = true;
            }
            else if (psource2 == this)
            {
                psource2 = new BSFaceGenKeyframeMultiple(*this);
                bdelete2 = true;
            }

            float fBlend = (afBlend < 0.0f) ? 0.0f : ((afBlend > 1.0f) ? 1.0f : afBlend);
            UInt32 uiNumQuantities = (psource1->GetNumQuantities() >= psource2->GetNumQuantities())
                ? psource1->GetNumQuantities() : psource2->GetNumQuantities();
            SetType((BS_FACEGEN_MORPH_TYPE)psource1->GetType());
            for (UInt32 i = 0; i < iNumQuantities; ++i)
            {
                if (fBlend == 0.0f || !psource2->IsValidQuantity(i))
                {
                    if (psource1->IsValidQuantity(i))
                        bchanged = SetQuantity(i, psource1->GetQuantity(i));
                }
                else if (fBlend == 1.0f || !psource1->IsValidQuantity(i))
                {
                    if (psource2->IsValidQuantity(i))
                        bchanged = SetQuantity(i, psource2->GetQuantity(i));
                }
                else if (psource1->IsValidQuantity(i) && psource2->IsValidQuantity(i))
                    bchanged = SetQuantity(i, psource1->GetQuantity(i) * (1.0f - fBlend) + psource2->GetQuantity(i) * fBlend);
            }
            if (bdelete1)
                delete psource1;
            if (bdelete2)
                delete psource2;
            return bchanged;
        }
    }
    return false;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0054E860 XB1.2.1 0x822A45D8 PC1.2 0x0054E9A0 PC1.1 0x00542470 PC1.0 0x00542B40 XB1.0 ?.
void BSFaceGenKeyframeMultiple::ResetQuantityArray(UInt32 aiNumQuantities, bool abForceZero)
{
    if (aiNumQuantities != iNumQuantities)
    {
        if (pQuantities)
        {
            delete[] this->pQuantities;
            pQuantities = 0;
        }
        this->iNumQuantities = aiNumQuantities;
        if (aiNumQuantities > 0)
        {
            pQuantities = new float[aiNumQuantities];
            BSFaceGenManager::ResetQuantityArray(pQuantities, iNumQuantities, abForceZero);
        }
    }
    if (iNumQuantities > 0)
        BSFaceGenManager::ResetQuantityArray(pQuantities, iNumQuantities, abForceZero);
}


// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0054EC30 XB1.2.1 0x822A3710 PC1.2 0x0054ED70 PC1.1 0x00541EB0 PC1.0 0x00542580 XB1.0 ?.
bool BSFaceGenKeyframeMultiple::MergeMorphDataFrom(BSFaceGenKeyframe* apSource,
    float afBlend, bool abMergeZeroes, bool abClearValueIfNoUpdate)
{
    BSFaceGenKeyframeMultiple* psource = (apSource && apSource->IsMultiple()) ?
        static_cast<BSFaceGenKeyframeMultiple*>(apSource) : 0;
    bool bchanged = false;
    if (!psource || psource == this || GetType() != psource->GetType())
        return false;
    if (GetNumQuantities() != psource->GetNumQuantities())
        return false;
    float fBlend;
    if (afBlend < 0.0f) fBlend = 0.0f;
    else if (afBlend > 1.0f) fBlend = 1.0f;
    else fBlend = afBlend;
    for (UInt32 i = 0; i < iNumQuantities; ++i)
    {
        if (!abMergeZeroes && IsNearlyEqual(psource->GetQuantity(i), 0.0f, 0.001f))
            continue;
        if ((psource->GetQuantity(i) >= 0.0f && psource->GetQuantity(i) <= 1.0f))
        {
            if (afBlend < 1.0f && (this->GetQuantity(i) >= 0.0f && this->GetQuantity(i) <= 1.0f))
                bchanged |= SetQuantity(i, GetQuantity(i) * (1.0f - fBlend) + psource->GetQuantity(i) * fBlend);
            else
                bchanged |= SetQuantity(i, psource->GetQuantity(i));
        }
        else if (abClearValueIfNoUpdate)
            bchanged |= SetQuantity(i, 3.402823466e38f);
    }
    return bchanged;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0054E5B0 XB1.2.1 0x822A3DE8 PC1.2 0x0054E6F0 PC1.1 0x00542090 PC1.0 0x00542760 XB1.0 ?.
bool BSFaceGenKeyframeMultiple::ClearData(bool abForceZero)
{
    bool breturn = false;
    float oldValue = GetTime();
    if (oldValue != 0.0f)
        breturn = true;
    SetTime(0.0f);
    for (UInt32 i = 0; i < GetNumQuantities(); ++i)
        if (IsValidQuantity(i)) { breturn = true; break; }
    ResetQuantityArray(GetNumQuantities(), abForceZero);
    return breturn;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0054E8E0 XB1.2.1 0x822A4710 PC1.2 0x0054EA20 PC1.1 0x005424E0 PC1.0 0x00542BB0 XB1.0 ?.
BSFaceGenKeyframeMultiple& BSFaceGenKeyframeMultiple::operator=(const BSFaceGenKeyframeMultiple& aOther)
{
    if (GetType() == aOther.GetType())
    {
        SetTime(aOther.GetTime());
        ResetQuantityArray(aOther.GetNumQuantities(), true);
        for (UInt32 i = 0; i < iNumQuantities; ++i)
            SetQuantity(i, aOther.GetQuantity(i));
    }
    return *this;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0054F100 XB1.2.1 0x822A3EE0 PC1.2 0x0054F240 PC1.1 0x00542A20 PC1.0 0x005430F0 XB1.0 ?.
BSFaceGenKeyframe* BSFaceGenKeyframeMultiple::CreateCopy()
{
    BSFaceGenKeyframeMultiple* preturn = new BSFaceGenKeyframeMultiple(*this);
    return preturn;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0054E630 XB1.2.1 0x822A3F48 PC1.2 0x0054E770 PC1.1 0x00542100 PC1.0 0x005427D0 XB1.0 ?.
void BSFaceGenKeyframeMultiple::CopyFrom(BSFaceGenKeyframe* apFrom)
{
    if (!apFrom || !apFrom->IsMultiple())
        return;
    BSFaceGenKeyframeMultiple* pfromMultiple =
        static_cast<BSFaceGenKeyframeMultiple*>(apFrom);
    SetType((BS_FACEGEN_MORPH_TYPE)apFrom->GetType());
    SetTime(apFrom->GetTime());
    ResetQuantityArray(pfromMultiple->GetNumQuantities(), true);
    for (UInt32 i = 0; i < iNumQuantities; ++i)
        SetQuantity(i, pfromMultiple->GetQuantity(i));
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0054E6C0 XB1.2.1 0x822A4060 PC1.2 0x0054E800 PC1.1 0x00542180 PC1.0 0x00542850 XB1.0 ?.
bool BSFaceGenKeyframeMultiple::Compare(BSFaceGenKeyframe* apOther)
{
    if (!apOther || !apOther->IsMultiple() || apOther->GetType() != GetType())
        return true;
    BSFaceGenKeyframeMultiple* pkeyframe =
        static_cast<BSFaceGenKeyframeMultiple*>(apOther);
    if (pkeyframe->GetNumQuantities() != GetNumQuantities()) return true;
    for (UInt32 i = 0; i < GetNumQuantities(); ++i)
        if (pkeyframe->GetQuantity(i) != GetQuantity(i)) return true;
    return false;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0054E770 XB1.2.1 0x822A41A8 PC1.2 0x0054E8B0 PC1.1 0x00542210 PC1.0 0x005428E0 XB1.0 ?.
float BSFaceGenKeyframeMultiple::GetStrength()
{
    float fmax = 0.0f;
    for (UInt32 i = 0; i < iNumQuantities; ++i)
        if (IsValidQuantity(i) && pQuantities[i] > fmax)
            fmax = this->pQuantities[i];
    return fmax;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0054E7C0 XB1.2.1 0x822A4238 PC1.2 0x0054E900 PC1.1 0x00542260 PC1.0 0x00542930 XB1.0 ?.
bool BSFaceGenKeyframeMultiple::IsEmpty() const
{
    for (UInt32 i = 0; i < iNumQuantities; ++i)
        if (IsValidQuantity(i) && pQuantities[i] > 0.0f) return false;
    return true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0054E800 XB1.2.1 0x822A42D0 PC1.2 0x0054E940 PC1.1 0x005422B0 PC1.0 0x00542980 XB1.0 ?.
void BSFaceGenKeyframeMultiple::SetToZero()
{
    BSFaceGenManager::SetToZero(pQuantities, iNumQuantities);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0054F170 XB1.2.1 0x822A4300 PC1.2 0x0054F2B0 PC1.1 0x005422D0 PC1.0 0x005429A0 XB1.0 ?.
bool BSFaceGenKeyframeMultiple::UpdateToTarget(float afTime, BSFaceGenKeyframe* apTarget)
{
    BSFaceGenKeyframeMultiple* pkeyframe = (apTarget && apTarget->IsMultiple()) ? static_cast<BSFaceGenKeyframeMultiple*>(apTarget) : 0;
    if (afTime <= 0.0f || !pkeyframe || pkeyframe->GetType() != GetType() || pkeyframe->GetNumQuantities() != GetNumQuantities() || !Compare(pkeyframe))
        return false;
    float fchange = (BSFaceGenAnimationData::GetExpressionTargetChangePerSec() + BSFaceGenAnimationData::GetExpressionStrengthAddPerSec() * apTarget->GetStrength()) * afTime;
        for (UInt32 i = 0; i < GetNumQuantities(); i++)
        {
            if (IsValidQuantity(i))
            {
                float fdiff = pkeyframe->GetQuantity(i) - GetQuantity(i);
                float fAbs = fabs(fdiff);
                if (fAbs < fchange)
                    SetQuantity(i, pkeyframe->GetQuantity(i));
                else if (fdiff < 0.0f)
                    SetQuantity(i, GetQuantity(i) - fchange);
                else if (fdiff > 0.0f)
                    SetQuantity(i, GetQuantity(i) + fchange);
            }
        }
        return true;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0054E820 XB1.2.1 0x822A4590 PC1.2 0x0054E960 PC1.1 0x00542430 PC1.0 0x00542B00 XB1.0 ?.
bool BSFaceGenKeyframeMultiple::IsValidQuantity(UInt32 aiWhichMorph) const
{
    return aiWhichMorph < iNumQuantities && pQuantities[aiWhichMorph] >= 0.0f &&
        this->pQuantities[aiWhichMorph] <= 1.0f;
}

// FUNCTION PC1.2.1 0x0054E9E0 XB1.2.1 0x822A3320 PC1.2 0x0054EB20 PC1.1 0x00542560 PC1.0 0x00542C30 XB1.0 ?.

// FUNCTION PC1.2.1 0x0054F330 XB1.2.1 0x822A3428 PC1.2 0x0054F470 PC1.1 0x00542A80 PC1.0 0x00543150 XB1.0 ?.

// FUNCTION PC1.2.1 0x0054A420 XB1.2.1 ? PC1.2 0x0054A4E0 PC1.1 0x0053EB90 PC1.0 0x0053F210 XB1.0 ?.
template class NiTListBase<NiTPointerAllocator<unsigned int>,BSFaceGenKeyframe *>;

// FUNCTION PC1.2.1 0x0054A430 XB1.2.1 0x822A2418 PC1.2 0x0054A4F0 PC1.1 0x0053EBD0 PC1.0 0x0053F220 XB1.0 ?.
template class NiTListBase<NiTPointerAllocator<unsigned int >, BSFaceGenKeyframe * >;

// FUNCTION PC1.2.1 0x0054BC50 XB1.2.1 0x822A24A8 PC1.2 0x0054BD10 PC1.1 0x0053F770 PC1.0 0x0053FDC0 XB1.0 ?.
template class NiTPointerListBase<NiTPointerAllocator<unsigned int>,BSFaceGenKeyframe *>;

template class NiTPointerList<BSFaceGenKeyframe *>;

// FUNCTION PC1.2.1 0x0054BCC0 XB1.2.1 0x8229DEF0 PC1.2 0x0054BD80 PC1.1 0x0053F7C0 PC1.0 0x0053FE50 XB1.0 ?.

BSFaceGenKeyframe::~BSFaceGenKeyframe()
{}

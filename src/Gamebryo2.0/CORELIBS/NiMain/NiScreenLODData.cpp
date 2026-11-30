// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiMain/NiScreenLODData.cpp).
#include <assert.h>
#include "Gamebryo2.0/CORELIBS/NiMain/NiCamera.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiLODNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMath.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiScreenLODData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStream.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiViewerStrings.h"
#include "Gamebryo2.0/CORELIBS/NiSystem/NiSystem.h"
#include <math.h>
#include <stdio.h>
#include <string.h>

// INIT PC1.2.1 0x00A0A6A0 XB1.2.1 ? PC1.2 0x00A06790 PC1.1 0x009EA850 PC1.0 0x009D9200 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B401C0 XB1.2.1 0x82A85A58 PC1.2 0x00BA50F8 PC1.1 0x00B671AC PC1.0 0x00B4D524 XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(NiScreenLODData, NiLODData);

// Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0073E630 XB1.2.1 0x8263A318 PC1.2 0x0090BBD0 PC1.1 0x007E50E0 PC1.0 0x007E4F40 XB1.0 ?.
NiScreenLODData::NiScreenLODData()
{
    m_kBound.SetCenterAndRadius(NiPoint3::ZERO, 0.0f);
    m_kWorldBound.SetCenterAndRadius(NiPoint3::ZERO, 0.0f);
    m_uiNumProportions = 0;
    m_pfProportions = NULL;
}

// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 0x007E5150 PC1.0 0x007E4FB0 XB1.0 ?.
NiScreenLODData::~NiScreenLODData()
{
    delete[] m_pfProportions;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0073EB60 XB1.2.1 0x8263A988 PC1.2 0x0090C100 PC1.1 0x007E55C0 PC1.0 0x007E5430 XB1.0 ?.
void NiScreenLODData::UpdateWorldData(NiLODNode* pkLOD)
{
    // Automatically create a bound if there isn't one
    if (m_kBound.GetRadius() == 0.0f)
    {
        AutoSetBound(pkLOD);
        return;
    }

    m_kWorldBound.Update(m_kBound, pkLOD->GetWorldTransform());
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0073EA40 XB1.2.1 0x8263A7D0 PC1.2 0x0090BFE0 PC1.1 0x007E54A0 PC1.0 0x007E5310 XB1.0 ?.
void NiScreenLODData::AutoSetBound(NiLODNode* pkLOD)
{
    pkLOD->UpdateAllChildren();

    // Clear the old world bound
    m_kWorldBound.SetRadius(0.0f);

    // Sum the world bound for all of the children
    // Loop thourgh all of the children updating them with the last
    // time the LOD node was updted with
    for (int iLoop = 0; iLoop < (int)pkLOD->GetArrayCount(); iLoop++)
    {
        NiAVObject* pkChild = pkLOD->GetAt(iLoop);
        
        if (pkChild != NULL)
        {
            m_kWorldBound.Merge(&pkChild->GetWorldBound());
        }
    }

    // Invert to a Local Bound
    NiTransform kWorldInverse;
    pkLOD->GetWorldTransform().Invert(kWorldInverse);
    m_kBound.Update(m_kWorldBound, kWorldInverse);
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (restructured).
// FUNCTION PC1.2.1 0x0073E6A0 XB1.2.1 0x8263A418 PC1.2 0x0090BC40 PC1.1 0x007E5170 PC1.0 0x007E4FD0 XB1.0 ?.
void NiScreenLODData::SetNumProportions(UInt32 uiNumProportions)
{
    // Don't allocate anything new if we already have what we neeed
    if (uiNumProportions == m_uiNumProportions)
        return;

    // Check for 0 proportions
    if (uiNumProportions == 0)
    {
        NiFree(m_pfProportions);
        m_pfProportions = NULL;
        m_uiNumProportions = 0;
        return;
    }

    float* pfNewProportions = new float[uiNumProportions];

    assert(pfNewProportions);

    if (m_pfProportions)
    {
#if OBLIVION_VERSION < OBLIVION_1_2_0214
        // 1.2 change: 1.0/1.1 checked the destination size before copying the proportions.
        NiMemcpy(pfNewProportions, uiNumProportions * sizeof(pfNewProportions[0]), m_pfProportions,
            sizeof(pfNewProportions[0]) * NiMin((int)m_uiNumProportions, (int)uiNumProportions));
#else
        memcpy(pfNewProportions, m_pfProportions, sizeof(pfNewProportions[0]) *
            NiMin((int)m_uiNumProportions, (int)uiNumProportions));
#endif
    }

    NiFree(m_pfProportions);

    m_pfProportions = pfNewProportions;
    m_uiNumProportions = uiNumProportions;
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0073E720 XB1.2.1 0x8263A4C0 PC1.2 0x0090BCC0 PC1.1 0x007E5200 PC1.0 0x007E5060 XB1.0 ?.
int NiScreenLODData::GetLODLevel(const NiCamera* pkCamera, NiLODNode* pkLOD) const
{
    assert(pkCamera);
    assert(pkLOD);

// The Rigerous solution for screen area is
//
// 4.0 * NI_PI * BoundRadius Squared
// ------------------------------------
// Distance Square * (Left - Right) * (Top - Bottom)
//
//
// We will be using simplifed algorithm that uses the proportion of
// (bound radius / Distance) / (Minimum Screen axis)
//
//  fMinScreenDimmension = NiMin( (fRight - fLeft) / 2.0f, 
//      (Top - Bottom) / 2.0f );
//  fProportion =  (fRatio / fMinScreenDimmension) 
//
// With the final simplification of inverting the screene dimminsion we can 
// turn the final division into a multiplication and gain performance
//
//  fInvMinScreenDimmension = NiMax(  2.0f / (fRight - fLeft),  
//      2.0f / (Top - Bottom));
//  fProportion =  fRatio * fMinScreenDimmension; 

    float fBoundViewDist = (m_kWorldBound.GetCenter() - 
        pkCamera->GetWorldTranslate()).Length();

    // Check for being inside the bounds or distance is near zero then return 
    // the highest level of detail
    if ((fBoundViewDist < m_kWorldBound.GetRadius()) ||
        (fBoundViewDist <= 0.000001f))
        return 0;

    float fRatio;
    const NiFrustum& kFrustum = pkCamera->GetViewFrustum();
    if (kFrustum.m_bOrtho)
    {
        fRatio = m_kWorldBound.GetRadius();
    }
    else
    {
        fRatio = m_kWorldBound.GetRadius() / fBoundViewDist;
    }

    // Find the inverted minimum Screen Dimminsion.
    float fInvMinScreenDimmension = NiMax( 
        2.0f / (kFrustum.m_fRight - kFrustum.m_fLeft), 
        2.0f / (kFrustum.m_fTop - kFrustum.m_fBottom));

    float fProportion = 
        fRatio * fInvMinScreenDimmension * pkCamera->GetLODAdjust();

    //  Inherent Ordering.
    //
    //      It is assumed that the LOD node has its children ordered from 
    // Highest level of detail(child 0) to the lowest level of detail (Child
    // N). It also assumes that only 1 child will ever be visible at any given
    // time and one child will always be visible (aka. NiSwitchNode) Given
    // these assumptions the NiScreenLODData needs to only save the far
    // boundary for each LOD level. A particular LOD level will be drawn until
    // it's screen space boundary is small then a "Far" proportion.
    //
    unsigned int uiIndex;
    for (uiIndex = 0; uiIndex < m_uiNumProportions; uiIndex++)
    {
        if (fProportion >= m_pfProportions[uiIndex])
        {
            return (int)uiIndex;
        }
    }
    
    //  Lowest Detail LOD has No Proportion
    //
    //      The lowest level of detail is assumed to have a far proportion of
    // zero because it should always be show. For this reason lowest level of
    // detail has no proportion. The number of proportions will be one less
    // than the number of LOD levels. (m_uiNumProportions = (Num LOD -1)).
    // You are only storing the bound conditions between LOD levels and the
    // lowest LOD has no far boundary. For this reason we can just return 
    // uiIndex which is now the lowest LOD level.
    return (int)uiIndex;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0073E860 XB1.2.1 ? PC1.2 0x0090BE00 PC1.1 0x007E52F0 PC1.0 0x007E5150 XB1.0 ?.
int NiScreenLODData::GetLODIndex(int iLODLevel) const
{
    if (iLODLevel < 0)
        return 0;
    if (iLODLevel >= (int) m_uiNumProportions)
        return m_uiNumProportions;

    return iLODLevel;
}

// Name src: Gamebryo 1.2.2.6. Locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (NiNew -> new; NIASSERT -> assert).
// FUNCTION PC1.2.1 0x0073E9A0 XB1.2.1 0x8263A730 PC1.2 0x0090BF40 PC1.1 0x007E5400 PC1.0 0x007E5270 XB1.0 ?.
NiLODData* NiScreenLODData::Duplicate()
{
    NiScreenLODData* pkData = new NiScreenLODData;
    assert(pkData);

    pkData->SetBound(m_kBound);

    pkData->SetNumProportions(m_uiNumProportions);

    unsigned int uiDestSize = sizeof(m_pfProportions[0]) * 
        m_uiNumProportions;
    NiMemcpy(pkData->m_pfProportions, m_pfProportions, uiDestSize);

    return (NiLODData*)pkData;
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0073EAC0 XB1.2.1 0x8263A880 PC1.2 0x0090C060 PC1.1 0x007E5520 PC1.0 0x007E5390 XB1.0 ?.
NiObject* NiScreenLODData::CreateClone(NiCloningProcess& kCloning)
{
    NiScreenLODData* pData = new NiScreenLODData;
    assert(pData);
    CopyMembers(pData, kCloning);
    return pData;
}

// Name src: inferred.
// FUNCTION PC1.2.1 - XB1.2.1 0x8263A5A0 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
void NiScreenLODData::CopyMembers(NiScreenLODData* pkDest, NiCloningProcess&)
{
    pkDest->m_kBound = m_kBound;
    pkDest->SetNumProportions(m_uiNumProportions);
    memcpy(pkDest->m_pfProportions, m_pfProportions,
        sizeof(float) * m_uiNumProportions);
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0073EB90 XB1.2.1 0x8263A9B0 PC1.2 0x0090C130 PC1.1 0x007E5600 PC1.0 0x007E5470 XB1.0 ?.
void NiScreenLODData::LoadBinary(NiStream& kStream)
{
    NiLODData::LoadBinary(kStream);

    // Stream in the Bounds
    m_kBound.LoadBinary(kStream);
    m_kWorldBound.LoadBinary(kStream);

    // Load the number of proportions
    unsigned int uiProportions;
    NiStreamLoadBinary(kStream, uiProportions);

    SetNumProportions(uiProportions);

    // Load each of the proportions
    for (unsigned int i = 0; i < uiProportions; i++)
    {
        NiStreamLoadBinary(kStream, m_pfProportions[i]);
    }
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0073EC30 XB1.2.1 0x8263A8D0 PC1.2 0x0090C1D0 PC1.1 0x007E56A0 PC1.0 0x007E5510 XB1.0 ?.
void NiScreenLODData::SaveBinary(NiStream& kStream)
{
    NiLODData::SaveBinary(kStream);

    // Save the Bounds
    m_kBound.SaveBinary(kStream);
    m_kWorldBound.SaveBinary(kStream);

    // Save the number of proportions
    NiStreamSaveBinary(kStream, m_uiNumProportions);

    // Save each proportion
    for (unsigned int i = 0; i < m_uiNumProportions; i++)
    {
        NiStreamSaveBinary(kStream, m_pfProportions[i]);
    }
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0073E8F0 XB1.2.1 0x8263A668 PC1.2 0x0090BE90 PC1.1 0x007E5370 PC1.0 0x007E51E0 XB1.0 ?.
bool NiScreenLODData::IsEqual(NiObject* pkObject)
{
    NiScreenLODData* pkLOD = (NiScreenLODData*) pkObject;

    if (m_kBound != pkLOD->m_kBound)
        return false;

    if (m_kWorldBound != pkLOD->m_kWorldBound)
        return false;

    if (m_uiNumProportions != pkLOD->m_uiNumProportions)
        return false;

    for (unsigned int i = 0; i < m_uiNumProportions; i++)
    {
        if (pkLOD->m_pfProportions[i] != m_pfProportions[i])
        {
            return false;
        }
    }

    return true;
}

// Name src: EXE. Args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x0073ECC0 XB1.2.1 0x8263AA70 PC1.2 0x0090C260 PC1.1 0x007E5730 PC1.0 0x007E55A0 XB1.0 ?.
void NiScreenLODData::GetViewerStrings(NiViewerStringsArray* pkStrings)
{
    pkStrings->Add(NiGetViewerString(NiScreenLODData::ms_RTTI.GetName()));

    pkStrings->Add(m_kBound.GetViewerString("Bound"));

    pkStrings->Add(m_kWorldBound.GetViewerString("World Bound"));

    for (unsigned int i = 0; i < m_uiNumProportions; i++)
    {
        char* pcString = NiAlloc(char, 128);

        NiSprintf(pcString, 128, "Proportion[%d] = %g", i, 
            m_pfProportions[i]);
        pkStrings->Add(pcString);
    }
}

// FUNCTION PC1.2.1 0x0073E960 XB1.2.1 0x8263A3B0 PC1.2 0x0090BF00 PC1.1 0x007E53E0 PC1.0 0x007E5250 XB1.0 ?.

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0073E880 XB1.2.1 0x8263A620 PC1.2 0x0090BE20 PC1.1 0x007E5310 PC1.0 0x007E5170 XB1.0 ?.
NiObject* NiScreenLODData::CreateObject()
{
    return new NiScreenLODData;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x006EC2C0 XB1.2.1 ? PC1.2 F0x0091C400 PC1.1 F0x00770820 PC1.0 F0x007AF4B0 XB1.0 ?.
bool NiScreenLODData::RegisterStreamables(NiStream& kStream)
{
    return NiLODData::RegisterStreamables(kStream);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x006EC2D0 XB1.2.1 ? PC1.2 F0x00986AF0 PC1.1 F0x007DEE90 PC1.0 0x007E51D0 XB1.0 ?.
void NiScreenLODData::LinkObject(NiStream& kStream)
{
    NiLODData::LinkObject(kStream);
}

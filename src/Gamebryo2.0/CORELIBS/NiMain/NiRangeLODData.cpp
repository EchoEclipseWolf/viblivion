// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiMain/NiRangeLODData.cpp).
#include <assert.h>
#include "Gamebryo2.0/CORELIBS/NiMain/NiAVObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCamera.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCloningProcess.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiLODNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMath.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRangeLODData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStream.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTransform.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiViewerStrings.h"
#include "Gamebryo2.0/CORELIBS/NiSystem/NiSystem.h"
#include <math.h>
#include <new>
#include <stdio.h>
#include <string.h>

// INIT PC1.2.1 0x00A0A080 XB1.2.1 ? PC1.2 0x00A06090 PC1.1 0x009DBE60 PC1.0 0x009CA810 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3FD78 XB1.2.1 0x82A85598 PC1.2 0x00BA4C78 PC1.1 0x00B621CC PC1.0 0x00B4854C XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(NiRangeLODData, NiLODData);

// Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x007249A0 XB1.2.1 ? PC1.2 0x008F02F0 PC1.1 0x0070C540 PC1.0 0x0070C720 XB1.0 ?.
NiRangeLODData::NiRangeLODData()
{
    m_kCenter = NiPoint3::ZERO;
    m_uiNumRanges = 0;
    m_pkRanges = NULL;
}

// FUNCTION PC1.2.1 0x00724F40 XB1.2.1 0x826197E8 PC1.2 0x008F0890 PC1.1 0x0070CA90 PC1.0 0x0070CC70 XB1.0 ?.
NiRangeLODData::~NiRangeLODData()
{
    delete[] m_pkRanges;
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x007249F0 XB1.2.1 0x82619850 PC1.2 0x008F0340 PC1.1 0x0070C5B0 PC1.0 0x0070C790 XB1.0 ?.
void NiRangeLODData::UpdateWorldData(NiLODNode* pkLOD)
{
    assert(pkLOD);

    const NiTransform& kWorld = pkLOD->GetWorldTransform();

    // Update the World Center
    m_kWorldCenter = kWorld.m_Rotate * (kWorld.m_fScale * m_kCenter) + 
        kWorld.m_Translate;

    for (unsigned int i = 0; i < m_uiNumRanges; i++)
    {
        m_pkRanges[i].m_fWorldNear = kWorld.m_fScale * 
            m_pkRanges[i].m_fNear;

        m_pkRanges[i].m_fWorldFar = kWorld.m_fScale * 
            m_pkRanges[i].m_fFar;
    }
}

// Name src: Gamebryo 1.2.2.6. Locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (NiNew -> new; NIASSERT -> assert).
// FUNCTION PC1.2.1 0x00724F80 XB1.2.1 0x82619C68 PC1.2 0x008F08D0 PC1.1 0x0070CAB0 PC1.0 0x0070CC90 XB1.0 ?.
NiLODData* NiRangeLODData::Duplicate()
{
    NiRangeLODData* pkData = new NiRangeLODData;
    assert(pkData);

    pkData->SetCenter(m_kCenter);

    pkData->SetNumRanges(m_uiNumRanges);

    unsigned int uiDestSize = sizeof(m_pkRanges[0]) * m_uiNumRanges;
    NiMemcpy(pkData->m_pkRanges, m_pkRanges, uiDestSize);
   
    return (NiLODData*)pkData;
}

// Name & args src: Gamebryo 1.2.2.6. Locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (restructured).
// FUNCTION PC1.2.1 0x00724AB0 XB1.2.1 0x82619960 PC1.2 0x008F0400 PC1.1 0x0070C660 PC1.0 0x0070C840 XB1.0 ?.
void NiRangeLODData::SetNumRanges(UInt32 uiNumRanges)
{
    // Check to see if the ranges has changed
    if (uiNumRanges == m_uiNumRanges)
        return;

    // Check for 0 ranges;
    if (uiNumRanges == 0)
    {
        NiFree(m_pkRanges);
        m_pkRanges = NULL;
        m_uiNumRanges = 0;
        return;
    }

    // Allocate the new ranges
    Range* pkNewRanges = new Range[uiNumRanges];

    assert(pkNewRanges);

    // Copy over the old range Values
    if (m_pkRanges)
    {
        unsigned int uiDestSize = sizeof(pkNewRanges[0]) * NiMin(
            (int)m_uiNumRanges, (int)uiNumRanges);
        NiMemcpy(pkNewRanges, m_pkRanges, uiDestSize);
    }

    // Delete the old ranges
    NiFree(m_pkRanges);

    m_pkRanges = pkNewRanges;
    m_uiNumRanges = uiNumRanges;
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00724B30 XB1.2.1 0x82619D00 PC1.2 0x008F0480 PC1.1 0x0070C6F0 PC1.0 0x0070C8D0 XB1.0 ?.
int NiRangeLODData::GetLODLevel(const NiCamera* pkCamera, NiLODNode* pkLOD) const
{
    assert(pkCamera);
    assert(pkLOD);

    NiPoint3 kDiff = m_kWorldCenter - pkCamera->GetWorldLocation();

    float fDist = NiAbs(pkCamera->GetWorldDirection().Dot(kDiff) * 
        pkCamera->GetLODAdjust());

    for (unsigned int uiIndex = 0; uiIndex < m_uiNumRanges; uiIndex++)
    {
        if ((fDist >= m_pkRanges[uiIndex].m_fWorldNear) &&
            (fDist < m_pkRanges[uiIndex].m_fWorldFar))
        {
            return uiIndex;
        }
    }

    return -1;
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00724C00 XB1.2.1 0x82619A08 PC1.2 0x008F0550 PC1.1 0x0070C7C0 PC1.0 0x0070C9A0 XB1.0 ?.
int NiRangeLODData::GetLODIndex(int iLODLevel) const
{
    iLODLevel = NiMax(iLODLevel, 0);
    iLODLevel = NiMin(iLODLevel, m_uiNumRanges - 1);

    float fMinDistance = -NI_INFINITY;
    int iLastIndex = -1;

    // Loop once for each LOD Level you want
    for (int iLLoop = 0; iLLoop <= iLODLevel; iLLoop++)
    {
        float fMinNear = NI_INFINITY;

        // Find the Minimum LOD that is greater then the last LOD
        for(int iRLoop = 0; iRLoop < (int)m_uiNumRanges; iRLoop++)
        {
            if ((m_pkRanges[iRLoop].m_fNear > fMinDistance) &&
                (m_pkRanges[iRLoop].m_fNear <= fMinNear))
            {
                fMinDistance = m_pkRanges[iRLoop].m_fNear;
                fMinNear = m_pkRanges[iRLoop].m_fNear;
                iLastIndex = iRLoop;
            }
        }
    }

    return iLastIndex;
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00725050 XB1.2.1 0x82619D98 PC1.2 0x008F09A0 PC1.1 0x0070CB70 PC1.0 0x0070CD50 XB1.0 ?.
NiObject* NiRangeLODData::CreateClone(NiCloningProcess& kCloning)
{
    NiRangeLODData* pData = new NiRangeLODData;
    assert(pData);
    CopyMembers(pData, kCloning);
    return pData;
}

// Name & args src: Gamebryo 1.2.2.6. Locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (NIASSERT -> assert).
// FUNCTION PC1.2.1 0x00724DD0 XB1.2.1 0x82619B88 PC1.2 0x008F0720 PC1.1 0x0070C930 PC1.0 0x0070CB10 XB1.0 ?.
void NiRangeLODData::CopyMembers(NiRangeLODData* pkDest, NiCloningProcess& kCloning)
{
    assert(pkDest);

    // Set the Center use for all LOD Levels
    pkDest->m_kCenter = m_kCenter;
 
    pkDest->m_kWorldCenter = m_kWorldCenter;

    // Duplicate the Ranges
    pkDest->SetNumRanges(m_uiNumRanges);

    unsigned int uiDestSize = sizeof(m_pkRanges[0]) * m_uiNumRanges;
    NiMemcpy(pkDest->m_pkRanges, m_pkRanges, uiDestSize);

}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00724E30 XB1.2.1 ? PC1.2 0x008F0780 PC1.1 0x0070C990 PC1.0 0x0070CB70 XB1.0 ?.
NiObject* NiRangeLODData::CreateObject()
{
    return new NiRangeLODData;
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00725100 XB1.2.1 0x82619EC0 PC1.2 0x008F0A50 PC1.1 0x0070CC10 PC1.0 0x0070CDF0 XB1.0 ?.
void NiRangeLODData::LoadBinary(NiStream& kStream)
{
    NiLODData::LoadBinary(kStream);

    m_kCenter.LoadBinary(kStream);

    unsigned int uiRanges;
    NiStreamLoadBinary(kStream, uiRanges);

    SetNumRanges(uiRanges);

    for (unsigned int i = 0; i < uiRanges; i++)
    {
        NiStreamLoadBinary(kStream, m_pkRanges[i].m_fNear);
        NiStreamLoadBinary(kStream, m_pkRanges[i].m_fFar);
    }
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x007251C0 XB1.2.1 0x82619DE8 PC1.2 0x008F0B10 PC1.1 0x0070CCC0 PC1.0 0x0070CEA0 XB1.0 ?.
void NiRangeLODData::SaveBinary(NiStream& kStream)
{
    NiLODData::SaveBinary(kStream);

    m_kCenter.SaveBinary(kStream);

    NiStreamSaveBinary(kStream, m_uiNumRanges);

    for (unsigned int i = 0; i < m_uiNumRanges; i++)
    {
        NiStreamSaveBinary(kStream, m_pkRanges[i].m_fNear);
        NiStreamSaveBinary(kStream, m_pkRanges[i].m_fFar);
    }
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00724ED0 XB1.2.1 0x826196F8 PC1.2 0x008F0820 PC1.1 0x0070CA20 PC1.0 0x0070CC00 XB1.0 ?.
bool NiRangeLODData::IsEqual(NiObject* pkObject)
{
    NiRangeLODData* pkLOD = (NiRangeLODData*) pkObject;

    if (m_uiNumRanges != pkLOD->m_uiNumRanges)
        return false;

    for (unsigned int i = 0; i < m_uiNumRanges; i++)
    {
        if ((pkLOD->m_pkRanges[i].m_fNear != m_pkRanges[i].m_fNear) ||
            (pkLOD->m_pkRanges[i].m_fFar != m_pkRanges[i].m_fFar))
        {
            return false;
        }
    }

    return true;
}

// Name src: EXE. Args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x00725270 XB1.2.1 0x82619FA0 PC1.2 0x008F0BC0 PC1.1 0x0070CD60 PC1.0 0x0070CF40 XB1.0 ?.
void NiRangeLODData::GetViewerStrings(NiViewerStringsArray* pkStrings)
{
    pkStrings->Add(NiGetViewerString(NiRangeLODData::ms_RTTI.GetName()));

    pkStrings->Add(m_kCenter.GetViewerString("m_kCenter"));

    pkStrings->Add(m_kWorldCenter.GetViewerString("m_kWorldCenter"));

    for (unsigned int i = 0; i < m_uiNumRanges; i++)
    {
        char* pcString = NiAlloc(char, 128);

        NiSprintf(pcString, 128, "range[%d] = %g   %g", i, 
            m_pkRanges[i].m_fNear, m_pkRanges[i].m_fFar);
        pkStrings->Add(pcString);
    }
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x006EC2D0 XB1.2.1 ? PC1.2 F0x00986AF0 PC1.1 F0x007DEE90 PC1.0 F0x007E51D0 XB1.0 ?.
void NiRangeLODData::LinkObject(NiStream& kStream)
{
    NiLODData::LinkObject(kStream);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x006EC2C0 XB1.2.1 ? PC1.2 F0x0091C400 PC1.1 F0x00770820 PC1.0 F0x007AF4B0 XB1.0 ?.
bool NiRangeLODData::RegisterStreamables(NiStream& kStream)
{
    return NiLODData::RegisterStreamables(kStream);
}

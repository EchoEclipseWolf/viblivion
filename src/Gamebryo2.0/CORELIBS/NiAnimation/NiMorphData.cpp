// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiAnimation/NiMorphData.cpp).
#include <assert.h>
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiAnimationPCH.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiBlendFloatInterpolator.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiFloatInterpolator.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiGeomMorpherController.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiMorphData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiGeometry.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMath.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStream.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiViewerStrings.h"
#include "Gamebryo2.0/CORELIBS/NiSystem/NiSystem.h"
#include <stdio.h>
#include <string.h>

// INIT PC1.2.1 0x00A05520 XB1.2.1 ? PC1.2 0x00A125A0 PC1.1 0x009E11A0 PC1.0 0x009CFB70 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3DE14 XB1.2.1 0x82A86D24 PC1.2 0x00BA8BFC PC1.1 0x00B64988 PC1.0 0x00B4AD10 XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(NiMorphData, NiObject);

// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
NiMorphData::MorphTarget::MorphTarget()
    : m_spLegacyInterpolator(0)
{
    m_aTargetVerts = 0;
    m_pcName = 0;
}

// Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006DE0D0 XB1.2.1 0x82686280 PC1.2 0x0097A600 PC1.1 0x0077DEC0 PC1.0 0x0077E090 XB1.0 ?.
NiMorphData::MorphTarget::~MorphTarget()
{
    delete[] m_aTargetVerts;
    delete[] m_pcName;
}

// Name src: OR PDB. Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x004B2460 XB1.2.1 ? PC1.2 F0x0046C940 PC1.1 F0x0077DD90 PC1.0 F0x007FF000 XB1.0 ?.
const char* NiMorphData::MorphTarget::GetName()
{
    return m_pcName;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void NiMorphData::MorphTarget::ReplaceTargetVerts(NiPoint3* vertices)
{
    delete[] m_aTargetVerts;
    m_aTargetVerts = vertices;
}

// 2.0: no null check, NiStrcpy (strcpy_s) copy, as in the 2.x string idiom
// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 0x0077DDA0 PC1.0 0x0077DF70 XB1.0 ?.
void NiMorphData::MorphTarget::SetName(const char* pcName)
{
    delete[] m_pcName;

#if OBLIVION_VERSION < OBLIVION_1_2_0214  // 1.2 change: 1.0/1.1 accepted a null name and cleared it.
    if (pcName)
    {
        unsigned int uiLen = strlen(pcName) + 1;
        m_pcName = new char[uiLen];
        NiStrcpy(m_pcName, uiLen, pcName);
    }
    else
    {
        m_pcName = 0;
    }
#else
    unsigned int uiLen = strlen(pcName) + 1;
    m_pcName = new char[uiLen];
    NiStrcpy(m_pcName, uiLen, pcName);
#endif
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void NiMorphData::MorphTarget::SetLegacyInterpolator(
    NiInterpolator* interpolator)
{
    m_spLegacyInterpolator = interpolator;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x006DE2F0 XB1.2.1 0x826865F8 PC1.2 0x0097A7A0 PC1.1 0x0077E070 PC1.0 0x0077E230 XB1.0 ?.
void NiMorphData::MorphTarget::LoadBinary(
    NiStream& kStream, UInt32 vertexCount)
{
    kStream.LoadCString(m_pcName);
    if (kStream.GetFileVersion() >= 0x0A010068 && kStream.m_BSStreamHeader.uiVersion < 10)
    {
        UInt32 legacyCount;
        NiStreamLoadBinary(kStream, legacyCount);
    }
    m_aTargetVerts = new NiPoint3[vertexCount];
    NiStreamLoadBinary(kStream, (float*)m_aTargetVerts, vertexCount * 3);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void NiMorphData::MorphTarget::SaveBinary(
    NiStream& stream, UInt32 vertexCount)
{
    stream.SaveCString(m_pcName);
    if (vertexCount)
        NiStreamSaveBinary(stream, (float*)m_aTargetVerts, vertexCount * 3);
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x006DE110 XB1.2.1 0x82686408 PC1.2 0x0097A640 PC1.1 0x0077DF00 PC1.0 0x0077E0D0 XB1.0 ?.
bool NiMorphData::MorphTarget::IsEqual(
    MorphTarget* pkOther, UInt32 vertexCount)
{
    for (UInt32 i = 0; i < vertexCount; ++i)
    {
        NiPoint3 otherVertex = pkOther->GetTargetVert(i);
        NiPoint3 vertex = GetTargetVert(i);
        if (vertex != otherVertex)
            return false;
    }
    if ((!m_pcName && pkOther->m_pcName) || (m_pcName && !pkOther->m_pcName))
        return false;
    if (NiStricmp(m_pcName, pkOther->m_pcName) != 0)
        return false;
    return true;
}

// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
NiMorphData::NiMorphData()
    : m_uiNumTargets(0), m_uiNumVertsPerTarget(0), m_aMorphTargets(0),
      m_bRelativeTargets(false)
{
}

// Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006DE390 XB1.2.1 0x82686308 PC1.2 0x0097A840 PC1.1 0x0077E100 PC1.0 0x0077E2C0 XB1.0 ?.
NiMorphData::~NiMorphData()
{
    delete[] m_aMorphTargets;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void NiMorphData::ReplaceTargets(MorphTarget* targets, UInt32 targetCount,
    UInt32 verticesPerTarget)
{
    delete[] m_aMorphTargets;
    m_aMorphTargets = targets;
    m_uiNumTargets = targetCount;
    m_uiNumVertsPerTarget = verticesPerTarget;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void NiMorphData::SetAndAdjustRelativeTargets(bool relative)
{
    if (m_bRelativeTargets == relative) return;
    m_bRelativeTargets = relative;
    if (!m_aMorphTargets) return;
    NiPoint3* base = m_aMorphTargets[0].GetTargetVerts();
    for (UInt32 target = 1; target < m_uiNumTargets; ++target)
    {
        NiPoint3* vertices = m_aMorphTargets[target].GetTargetVerts();
        for (UInt32 vertex = 0; vertex < m_uiNumVertsPerTarget; ++vertex)
        {
            if (relative) vertices[vertex] -= base[vertex];
            else vertices[vertex] += base[vertex];
        }
    }
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006DDF90 XB1.2.1 0x826861F8 PC1.2 0x0097A570 PC1.1 0x0077DE30 PC1.0 0x0077E000 XB1.0 ?.
NiObject* NiMorphData::CreateObject()
{
    return new NiMorphData;
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (sprintf -> NiSprintf; +,256).
// FUNCTION PC1.2.1 0x006DE410 XB1.2.1 0x82686740 PC1.2 0x0097A8C0 PC1.1 0x0077E170 PC1.0 0x0077E330 XB1.0 ?.
void NiMorphData::LoadBinary(NiStream& stream)
{
    NiObject::LoadBinary(stream);

    NiStreamLoadBinary(stream, m_uiNumTargets);
    NiStreamLoadBinary(stream, m_uiNumVertsPerTarget);

    NiBool bRelativeTargets;
    NiStreamLoadBinary(stream, bRelativeTargets);
    m_bRelativeTargets = (bRelativeTargets == 1);

    assert (m_uiNumTargets && m_uiNumVertsPerTarget);
    m_aMorphTargets = new MorphTarget[m_uiNumTargets];
    
    for (unsigned int uiI = 0; uiI < m_uiNumTargets; uiI++)
    {
        if (stream.GetFileVersion() < NiStream::GetVersion(10, 1, 0, 104))
        {
            char acString[256];
            unsigned int uiNumKeys;
            NiFloatKey::KeyType eType;
            NiStreamLoadBinary(stream, uiNumKeys);
            NiStreamLoadEnum(stream, eType);
            
            if (uiNumKeys > 0)
            {
                unsigned char ucSize = NiFloatKey::GetKeySize(eType);

                NiFloatKey::CreateFunction cf =
                    NiFloatKey::GetCreateFunction(eType);
     
                NiFloatKey* pkMorphKeys = (NiFloatKey*) cf(stream, uiNumKeys);

                NiFloatKey::FillDerivedValsFunction derived =
                    NiFloatKey::GetFillDerivedFunction(eType);
                derived((NiAnimationKey*) pkMorphKeys, uiNumKeys, ucSize);

                NiFloatInterpolator* pkInterp = new NiFloatInterpolator();
                pkInterp->ReplaceKeys(pkMorphKeys, uiNumKeys, eType);
                m_aMorphTargets[uiI].SetLegacyInterpolator(pkInterp);
                pkInterp->Collapse();
            }

            NiSprintf(acString, 256, "MT %d", uiI);
            m_aMorphTargets[uiI].SetName(acString);

            NiPoint3* aTargetVerts = new NiPoint3[m_uiNumVertsPerTarget];
            for (unsigned int uiJ = 0; uiJ < m_uiNumVertsPerTarget; uiJ++)
                aTargetVerts[uiJ].LoadBinary(stream);

            m_aMorphTargets[uiI].ReplaceTargetVerts(aTargetVerts);
            continue;
        }

        m_aMorphTargets[uiI].LoadBinary(stream, m_uiNumVertsPerTarget);
    }
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006DE790 XB1.2.1 0x82686AA8 PC1.2 0x0097AC40 PC1.1 0x0077E470 PC1.0 0x0077E630 XB1.0 ?.
void NiMorphData::SaveBinary(NiStream& stream)
{
    NiObject::SaveBinary(stream);

    NiStreamSaveBinary(stream, m_uiNumTargets);
    NiStreamSaveBinary(stream, m_uiNumVertsPerTarget);

    NiBool bRelativeTargets = m_bRelativeTargets;
    NiStreamSaveBinary(stream, bRelativeTargets);

    for (unsigned int uiI = 0; uiI < m_uiNumTargets; uiI++)
    {
        m_aMorphTargets[uiI].SaveBinary(stream, m_uiNumVertsPerTarget);
    }

}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006DE1E0 XB1.2.1 0x82686520 PC1.2 0x0097A710 PC1.1 0x0077DFE0 PC1.0 0x0077E1A0 XB1.0 ?.
bool NiMorphData::IsEqual(NiObject* pObject)
{
    if (!NiObject::IsEqual(pObject))
        return false;

    NiMorphData* pData = (NiMorphData*) pObject;

    if ( m_uiNumTargets != pData->m_uiNumTargets
    ||   m_uiNumVertsPerTarget != pData->m_uiNumVertsPerTarget
    ||   m_bRelativeTargets != pData->m_bRelativeTargets)
    {
        return false;
    }

    for (unsigned int uiI = 0; uiI < m_uiNumTargets; uiI++)
    {
        if (!GetTarget(uiI)->IsEqual(pData->GetTarget(uiI), 
            m_uiNumVertsPerTarget))
        {
            return false;
        }
    }

    return true;
}

// Name src: EXE. Args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x006DE8B0 XB1.2.1 0x82686BC0 PC1.2 0x0097AD60 PC1.1 0x0077E590 PC1.0 0x0077E750 XB1.0 ?.
void NiMorphData::GetViewerStrings(NiViewerStringsArray* pStrings)
{
    NiObject::GetViewerStrings(pStrings);

    pStrings->Add(NiGetViewerString(NiMorphData::ms_RTTI.GetName()));

    pStrings->Add(NiGetViewerString("m_uiNumTargets",m_uiNumTargets));
    pStrings->Add(NiGetViewerString("m_uiNumVertsPerTarget",
        m_uiNumVertsPerTarget));

    pStrings->Add(NiGetViewerString("MorphTargets"));
    for (unsigned int ui = 0; ui < m_uiNumTargets; ui++)
    {
        NiMorphData::MorphTarget* pkTarget = GetTarget(ui);
        pStrings->Add(NiGetViewerString("m_pcName", 
            (const char*)pkTarget->GetName()));
    }

}

// FUNCTION PC1.2.1 0x006DE890 XB1.2.1 0x826866C8 PC1.2 0x0097AD40 PC1.1 0x0077E570 PC1.0 0x0077E730 XB1.0 ?.

// Name src: OR PDB. Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x00452A60 XB1.2.1 ? PC1.2 F0x0053AEB0 PC1.1 0x0077DFD0 PC1.0 F0x007FF190 XB1.0 ?.
NiInterpolator* NiMorphData::MorphTarget::GetLegacyInterpolator()
{
    return m_spLegacyInterpolator;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x006E7270 XB1.2.1 ? PC1.2 F0x009741F0 PC1.1 F0x00774AF0 PC1.0 F0x0072AB40 XB1.0 ?.
bool NiMorphData::RegisterStreamables(NiStream& stream)
{
    return NiObject::RegisterStreamables(stream);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x006E7260 XB1.2.1 ? PC1.2 F0x008FF610 PC1.1 F0x0079E6B0 PC1.0 F0x0068F0D0 XB1.0 ?.
void NiMorphData::LinkObject(NiStream& stream)
{
    NiObject::LinkObject(stream);
}

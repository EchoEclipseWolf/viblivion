// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiMain/NiMaterialProperty.cpp).
#include <assert.h>
#include "Gamebryo2.0/CORELIBS/NiMain/NiMaterialProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRenderer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStream.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiViewerStrings.h"

// INIT PC1.2.1 0x00A09C40 XB1.2.1 ? PC1.2 0x00A05C50 PC1.1 0x009DBBF0 PC1.0 0x009CA5A0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3FA9C XB1.2.1 0x82A85224 PC1.2 0x00BA499C PC1.1 0x00B62080 PC1.0 0x00B48400 XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(NiMaterialProperty, NiProperty);

// Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x007095A0 XB1.2.1 0x825FA348 PC1.2 0x008D4D30 PC1.1 0x006FFB30 PC1.0 0x006FFD60 XB1.0 ?.
NiMaterialProperty::NiMaterialProperty()
{
    m_amb.r = m_amb.g = m_amb.b = 0.5f;
    m_diff.r = m_diff.g = m_diff.b = 0.5f;
    m_spec.r = m_spec.g = m_spec.b = 0.0f;
    m_emit.r = m_emit.g = m_emit.b = 0.0f;
    m_fShine = 4.0f;

   m_fAlpha = 1.0f;
    
#if !defined(WIN32) && !defined(_XENON)
    ms_kCritSec.Lock();
    m_iIndex = ms_iNextIndex++;    
    ms_kCritSec.Unlock();
#else
    m_iIndex = InterlockedIncrement((LONG*)&ms_iNextIndex);
#endif

    m_uiRevID = 1;

#if defined(WIN32) || defined(_XENON)
    m_pvRendererData = 0;
#endif // defined(WIN32) || defined(_XENON)
}

// Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00404CC0 XB1.2.1 ? PC1.2 0x00404CD0 PC1.1 0x00777E90 PC1.0 0x004043E0 XB1.0 ?.
// FUNCTION PC1.2.1 0x00709640 XB1.2.1 ? PC1.2 0x008D4DE0 PC1.1 0x006FFC20 PC1.0 0x006FFE50 XB1.0 ?.
NiMaterialProperty::~NiMaterialProperty()
{
    NiRenderer::RemoveMaterial(this);
}

// GLOBAL PC1.2.1 0x00B25AF4 XB1.2.1 ? PC1.2 0x00B2C72C PC1.1 0x00AE4E50 PC1.0 0x00ACF840 XB1.0 ?. Name src: OR PDB
int NiMaterialProperty::ms_iNextIndex = 1;

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x007096A0 XB1.2.1 0x825FA280 PC1.2 0x008D4E40 PC1.1 0x006FFC80 PC1.0 0x006FFEB0 XB1.0 ?.
void NiMaterialProperty::CopyMembers(NiMaterialProperty* pDest, NiCloningProcess& kCloning)
{
    NiProperty::CopyMembers(pDest, kCloning);

    pDest->m_amb = m_amb;
    pDest->m_diff = m_diff;
    pDest->m_spec = m_spec;
    pDest->m_emit = m_emit;
    pDest->m_fShine = m_fShine;
    pDest->m_fAlpha = m_fAlpha;
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x007097B0 XB1.2.1 0x825FA458 PC1.2 0x008D4F40 PC1.1 0x006FFDA0 PC1.0 0x006FFFF0 XB1.0 ?.
NiObject* NiMaterialProperty::CreateClone(NiCloningProcess& kCloning)
{
    NiMaterialProperty* pDest = new NiMaterialProperty;
    CopyMembers(pDest, kCloning);
    return pDest;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x007099A0 XB1.2.1 0x825FA558 PC1.2 0x008D5130 PC1.1 0x006FFFA0 PC1.0 0x007001F0 XB1.0 ?.
void NiMaterialProperty::LoadBinary(NiStream& stream)
{
    NiProperty::LoadBinary(stream);
    m_amb.LoadBinary(stream);
    m_diff.LoadBinary(stream);
    m_spec.LoadBinary(stream);
    m_emit.LoadBinary(stream);
    NiStreamLoadBinary(stream, m_fShine);
    NiStreamLoadBinary(stream, m_fAlpha);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00709A20 XB1.2.1 0x825FA5F8 PC1.2 0x008D51B0 PC1.1 0x00700030 PC1.0 0x00700280 XB1.0 ?.
void NiMaterialProperty::SaveBinary(NiStream& stream)
{
    NiProperty::SaveBinary(stream);
    m_amb.SaveBinary(stream);
    m_diff.SaveBinary(stream);
    m_spec.SaveBinary(stream);
    m_emit.SaveBinary(stream);
    NiStreamSaveBinary(stream, m_fShine);
    NiStreamSaveBinary(stream, m_fAlpha);
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00709830 XB1.2.1 0x825FA698 PC1.2 0x008D4FC0 PC1.1 0x006FFE10 PC1.0 0x00700060 XB1.0 ?.
bool NiMaterialProperty::IsEqual(NiObject* pObject)
{
    if ( !NiProperty::IsEqual(pObject) )
        return false;

    NiMaterialProperty* pMat = (NiMaterialProperty*) pObject;

    if ( m_amb != pMat->m_amb
    ||   m_diff != pMat->m_diff
    ||   m_spec != pMat->m_spec
    ||   m_emit != pMat->m_emit
    ||   m_fShine != pMat->m_fShine
    ||   m_fAlpha != pMat->m_fAlpha )
    {
        return false;
    }

    return true;
}

// Name src: EXE. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x00709AA0 XB1.2.1 0x825FA828 PC1.2 0x008D5230 PC1.1 0x007000C0 PC1.0 0x00700310 XB1.0 ?.
void NiMaterialProperty::GetViewerStrings(NiViewerStringsArray* pStrings)
{
    NiProperty::GetViewerStrings(pStrings);

    pStrings->Add(NiGetViewerString(NiMaterialProperty::ms_RTTI.GetName()));

    pStrings->Add(m_amb.GetViewerString("m_amb"));
    pStrings->Add(m_diff.GetViewerString("m_diff"));
    pStrings->Add(m_spec.GetViewerString("m_spec"));
    pStrings->Add(m_emit.GetViewerString("m_emit"));
    pStrings->Add(NiGetViewerString("m_fShine",m_fShine));
    pStrings->Add(NiGetViewerString("m_fAlpha",m_fAlpha));
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x00741340 XB1.2.1 ? PC1.2 F0x008FE6A0 PC1.1 F0x007E4360 PC1.0 F0x006FFFB0 XB1.0 ?.
void NiMaterialProperty::LinkObject(NiStream& stream)
{
    NiProperty::LinkObject(stream);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00709780 XB1.2.1 ? PC1.2 F0x0090AE10 PC1.1 F0x007E4370 PC1.0 F0x006FFFC0 XB1.0 ?.
bool NiMaterialProperty::RegisterStreamables(NiStream& stream)
{
    return NiProperty::RegisterStreamables(stream);
}

// FUNCTION PC1.2.1 0x00709790 XB1.2.1 0x825FA4F0 PC1.2 0x008D4F20 PC1.1 0x006FFD80 PC1.0 0x006FFFD0 XB1.0 ?.

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00709710 XB1.2.1 0x825FA4A8 PC1.2 0x008D4EB0 PC1.1 0x006FFD20 PC1.0 0x006FFF50 XB1.0 ?.
NiObject* NiMaterialProperty::CreateObject()
{
    return new NiMaterialProperty;
}

// INIT PC1.2.1 0x00A09C60 XB1.2.1 ? PC1.2 0x00A05C70 PC1.1 0x009DBC10 PC1.0 0x009CA5C0 XB1.0 ?.
// DEST PC1.2.1 0x00A26A50 XB1.2.1 ? PC1.2 0x00A272D0 PC1.1 0x009FA610 PC1.0 0x009E8FA0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3FAA4 XB1.2.1 ? PC1.2 0x00BA49A4 PC1.1 0x00B6207C PC1.0 0x00B483FC XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiPointer<NiMaterialProperty> NiMaterialProperty::ms_spDefault;

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x007098B0 XB1.2.1 0x825FA7D0 PC1.2 0x008D5040 PC1.1 0x006FFEC0 PC1.0 0x00700110 XB1.0 ?.
void NiMaterialProperty::_SDMInit()
{
    ms_spDefault = new NiMaterialProperty;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00709960 XB1.2.1 ? PC1.2 0x008D50F0 PC1.1 0x006FFF60 PC1.0 0x007001B0 XB1.0 ?.
void NiMaterialProperty::_SDMShutdown()
{
    assert(ms_spDefault->GetRefCount() == 1);
    ms_spDefault = NULL;
}

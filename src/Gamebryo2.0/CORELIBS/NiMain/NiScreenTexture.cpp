// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiMain/NiScreenTexture.cpp).
#include <assert.h>
#include "Gamebryo2.0/CORELIBS/NiMain/NiAlphaProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRenderer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiScreenTexture.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStream.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTexturingProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiVertexColorProperty.h"

// INIT PC1.2.1 0x00A0A680 XB1.2.1 ? PC1.2 0x00A06770 PC1.1 0x009EA830 PC1.0 0x009D91E0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B401B8 XB1.2.1 ? PC1.2 0x00BA50F0 PC1.1 0x00B671A4 PC1.0 0x00B4D51C XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(NiScreenTexture, NiObject);

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0073E5B0 XB1.2.1 0x8263A268 PC1.2 0x0090BB50 PC1.1 0x007E5070 PC1.0 0x007E4ED0 XB1.0 ?.
NiObject* NiScreenTexture::CreateClone(NiCloningProcess& kCloning)
{
    NiScreenTexture* pkClone = new NiScreenTexture();
    assert(pkClone);
    CopyMembers(pkClone, kCloning);
    return pkClone;
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0073E150 XB1.2.1 0x82639E48 PC1.2 0x0090B6F0 PC1.1 0x007E4C10 PC1.0 0x007E4A70 XB1.0 ?.
void NiScreenTexture::CopyMembers(NiScreenTexture* pkDest, NiCloningProcess& kCloning)
{
    NiObject::CopyMembers(pkDest, kCloning);

    for (unsigned int i = 0; i < m_kScreenRects.GetSize(); i++)
    {
        ScreenRect kNewRect;
        const ScreenRect& kRect = m_kScreenRects.GetAt(i);

        kNewRect.m_sPixTop = kRect.m_sPixTop;
        kNewRect.m_sPixLeft = kRect.m_sPixLeft;
        kNewRect.m_usPixWidth = kRect.m_usPixWidth;
        kNewRect.m_usPixHeight = kRect.m_usPixHeight;
        kNewRect.m_usTexTop = kRect.m_usTexTop;
        kNewRect.m_usTexLeft = kRect.m_usTexLeft;
        kNewRect.m_kColor = kRect.m_kColor;

        pkDest->m_kScreenRects.Add(kNewRect);
    }

    pkDest->m_spTexProp = m_spTexProp;

    // Note that a revision ID of 0 implies that the object is static and can
    // be optimized in a renderer - it implies that the application does not
    // intend to morph the data
    pkDest->m_usDirtyFlags = m_usDirtyFlags;
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0073E2B0 XB1.2.1 0x82639F38 PC1.2 0x0090B850 PC1.1 0x007E4D70 PC1.0 0x007E4BD0 XB1.0 ?.
void NiScreenTexture::LoadBinary(NiStream& kStream)
{
    NiObject::LoadBinary(kStream);

    unsigned int uiNumRects;
    NiStreamLoadBinary(kStream, uiNumRects);

    for (unsigned int i = 0; i < uiNumRects; i++)
    {
        ScreenRect kRect;
        NiStreamLoadBinary(kStream, kRect.m_sPixTop);
        NiStreamLoadBinary(kStream, kRect.m_sPixLeft);
        NiStreamLoadBinary(kStream, kRect.m_usPixWidth);
        NiStreamLoadBinary(kStream, kRect.m_usPixHeight);
        NiStreamLoadBinary(kStream, kRect.m_usTexTop);
        NiStreamLoadBinary(kStream, kRect.m_usTexLeft);
        kRect.m_kColor.LoadBinary(kStream);

        m_kScreenRects.Add(kRect);
    }

    kStream.ReadLinkID();   // m_spTexProp
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0073DFC0 XB1.2.1 0x82639BF8 PC1.2 0x0090B560 PC1.1 0x007E4A80 PC1.0 0x007E48E0 XB1.0 ?.
void NiScreenTexture::LinkObject(NiStream& kStream)
{
    NiObject::LinkObject(kStream);

    m_spTexProp = (NiTexturingProperty*) kStream.GetObjectFromLinkID();
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0073E020 XB1.2.1 0x82639968 PC1.2 0x0090B5C0 PC1.1 0x007E4AE0 PC1.0 0x007E4940 XB1.0 ?.
bool NiScreenTexture::RegisterStreamables(NiStream& kStream)
{
    if(!NiObject::RegisterStreamables(kStream))
        return false;

    m_spTexProp->RegisterStreamables(kStream);

    return true;
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0073E440 XB1.2.1 0x8263A0C0 PC1.2 0x0090B9E0 PC1.1 0x007E4F00 PC1.0 0x007E4D60 XB1.0 ?.
void NiScreenTexture::SaveBinary(NiStream& kStream)
{
    NiObject::SaveBinary(kStream);

    unsigned int uiNumRects = m_kScreenRects.GetSize();
    NiStreamSaveBinary(kStream, uiNumRects);

    for (unsigned int i = 0; i < uiNumRects; i++)
    {
        const ScreenRect& kRect = m_kScreenRects.GetAt(i);
        NiStreamSaveBinary(kStream, kRect.m_sPixTop);
        NiStreamSaveBinary(kStream, kRect.m_sPixLeft);
        NiStreamSaveBinary(kStream, kRect.m_usPixWidth);
        NiStreamSaveBinary(kStream, kRect.m_usPixHeight);
        NiStreamSaveBinary(kStream, kRect.m_usTexTop);
        NiStreamSaveBinary(kStream, kRect.m_usTexLeft);
        NiColorA kColor = kRect.m_kColor;
        kColor.SaveBinary(kStream);
    }

    kStream.SaveLinkID(m_spTexProp);
}

// Name & args src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x0073E050 XB1.2.1 0x82639C48 PC1.2 0x0090B5F0 PC1.1 0x007E4B10 PC1.0 0x007E4970 XB1.0 ?.
bool NiScreenTexture::IsEqual(NiObject* pkObject)
{
    if (!NiObject::IsEqual(pkObject))
        return false;

    NiScreenTexture* pkTexture = static_cast<NiScreenTexture*>(pkObject);
    UInt32 uiNumRects = m_kScreenRects.GetSize();
    if (uiNumRects != pkTexture->m_kScreenRects.GetSize())
        return false;

    UInt32 i = 0;
    if (i < uiNumRects)
    {
        ScreenRect* lhsBase = m_kScreenRects.m_pBase;
        ScreenRect* rhsBase = pkTexture->m_kScreenRects.m_pBase;
        for (; i < uiNumRects; ++i)
        {
            ScreenRect* rhs = &rhsBase[i];
            ScreenRect* lhs = &lhsBase[i];
            if (lhs->m_sPixTop != rhs->m_sPixTop &&
                lhs->m_sPixLeft != rhs->m_sPixLeft &&
                lhs->m_usPixWidth != rhs->m_usPixWidth &&
                lhs->m_usPixHeight != rhs->m_usPixHeight &&
                lhs->m_usTexTop != rhs->m_usTexTop &&
                lhs->m_usTexLeft != rhs->m_usTexLeft &&
                lhs->m_kColor != rhs->m_kColor)
            {
                return false;
            }
        }
    }

    if (!m_spTexProp->IsEqual(pkTexture->m_spTexProp))
        return false;

    return true;
}

// Name src: EXE. Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0073DD60 XB1.2.1 ? PC1.2 0x0090B300 PC1.1 0x007E4860 PC1.0 0x007E46C0 XB1.0 ?.
void NiScreenTexture::GetViewerStrings(NiViewerStringsArray* pStrings)
{
    NiObject::GetViewerStrings(pStrings);
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 F0x0073DD70 XB1.2.1 ? PC1.2 F0x0090B310 PC1.1 F0x007E4870 PC1.0 F0x007E46D0 XB1.0 ?.
// FUNCTION PC1.2.1 0x0073DD70 XB1.2.1 ? PC1.2 0x0090B310 PC1.1 0x007E4870 PC1.0 0x007E46D0 XB1.0 ?.
template <>
void NiTPrimitiveArray<NiScreenTexture::ScreenRect>::SetSize(UInt32 maxSize)
{
    if (maxSize == m_uiMaxSize)
        return;

    NiScreenTexture::ScreenRect* values;
    if (maxSize > 0)
    {
        values = new NiScreenTexture::ScreenRect[maxSize];
        for (UInt32 i = 0; i < m_uiSize; ++i)
            values[i] = m_pBase[i];
    }
    else
        values = 0;

    delete[] m_pBase;
    m_pBase = values;
    m_uiMaxSize = maxSize;
}

// Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x0073DE50 XB1.2.1 ? PC1.2 0x0090B3F0 PC1.1 0x007E4940 PC1.0 0x007E47A0 XB1.0 ?.
NiScreenTexture::NiScreenTexture()
{
    m_usDirtyFlags = 0;
    m_pkBuffData = 0;
}

// FUNCTION PC1.2.1 0x0073E130 XB1.2.1 0x82639DF8 PC1.2 0x0090B6D0 PC1.1 0x007E4BF0 PC1.0 0x007E4A50 XB1.0 ?.

// Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0073DEB0 XB1.2.1 0x82639AE0 PC1.2 0x0090B450 PC1.1 0x007E4990 PC1.0 0x007E47F0 XB1.0 ?.
NiScreenTexture::~NiScreenTexture()
{
    NiRenderer::RemoveScreenTextureRendererData(this);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0073DF50 XB1.2.1 0x82639B78 PC1.2 0x0090B4F0 PC1.1 0x007E4A20 PC1.0 0x007E4880 XB1.0 ?.
NiObject* NiScreenTexture::CreateObject()
{
    return new NiScreenTexture;
}

// FUNCTION PC1.2.1 0x0073DD40 XB1.2.1 ? PC1.2 0x0090B2E0 PC1.1 0x007E4840 PC1.0 0x007E46A0 XB1.0 ?.

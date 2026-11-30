// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiMain/NiTransform.cpp).
#include "Gamebryo2.0/CORELIBS/NiMain/NiStream.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTransform.h"
#include <math.h>

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00718A50 XB1.2.1 0x8260BBC0 PC1.2 0x008E4430 PC1.1 0x00730380 PC1.0 0x00730590 XB1.0 ?.
void NiTransform::MakeIdentity()
{
    m_Rotate.MakeIdentity();
    m_Translate = NiPoint3::ZERO;
    m_fScale = 1.0f;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00718A80 XB1.2.1 0x8260BC20 PC1.2 0x008E4460 PC1.1 0x007303B0 PC1.0 0x007305C0 XB1.0 ?.
void NiTransform::Invert(NiTransform& kDest) const
{
    kDest.m_Rotate = m_Rotate.Transpose();
    kDest.m_fScale = 1.0f / m_fScale;
    kDest.m_Translate = kDest.m_fScale * (kDest.m_Rotate * -m_Translate);
}

// Name src: Gamebryo 1.2.2.6. Locals src: OR PDB.
// FUNCTION PC1.2.1 0x0053D7A0 XB1.2.1 0x82293AC8 PC1.2 0x0053D810 PC1.1 0x00531E60 PC1.0 0x00532410 XB1.0 ?.
NiTransform NiTransform::operator*(const NiTransform& b) const
{
    NiTransform Result;
    Result.m_fScale = m_fScale * b.m_fScale;
    Result.m_Rotate = m_Rotate * b.m_Rotate;
    Result.m_Translate = m_Translate + m_fScale * (m_Rotate * b.m_Translate);
    return Result;
}
// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x0053D4B0 XB1.2.1 0x82293A38 PC1.2 0x0053D520 PC1.1 0x00531E00 PC1.0 0x005323B0 XB1.0 ?.
NiPoint3 NiTransform::operator*(const NiPoint3& kPoint) const
{
    return (m_Rotate * kPoint) * m_fScale + m_Translate;
}
// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00718B70 XB1.2.1 0x8260BDB0 PC1.2 0x008E4550 PC1.1 0x007304A0 PC1.0 0x007306B0 XB1.0 ?.
void NiTransform::LoadBinary(NiStream& stream)
{
    m_Rotate.LoadBinary(stream);
    m_Translate.LoadBinary(stream);
    NiStreamLoadBinary(stream, m_fScale);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00718BB0 XB1.2.1 0x8260BE20 PC1.2 0x008E4590 PC1.1 0x007304E0 PC1.0 0x007306F0 XB1.0 ?.
void NiTransform::SaveBinary(NiStream& stream)
{
    m_Rotate.SaveBinary(stream);
    m_Translate.SaveBinary(stream);
    NiStreamSaveBinary(stream, m_fScale);
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x00718B20 XB1.2.1 0x8260BD00 PC1.2 0x008E4500 PC1.1 0x00730450 PC1.0 0x00730660 XB1.0 ?.
bool NiTransform::operator!=(const NiTransform& transform) const
{
    return m_Rotate != transform.m_Rotate ||
        m_Translate != transform.m_Translate ||
        m_fScale != transform.m_fScale;
}

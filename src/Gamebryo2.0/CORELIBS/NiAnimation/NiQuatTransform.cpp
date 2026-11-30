// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiAnimation/NiQuatTransform.cpp).
#include <float.h>
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiAnimationPCH.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiQuatTransform.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMath.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStream.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiViewerStrings.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMatrix3.h"

// GLOBAL PC1.2.1 0x00B24260 XB1.2.1 ? PC1.2 0x00B3031C PC1.1 0x00AE61B4 PC1.0 0x00AD0BA4 XB1.0 ?. Name src: Gamebryo 1.2.2.6
const NiPoint3 NiQuatTransform::INVALID_TRANSLATE(
    -3.402823466e+38F, -3.402823466e+38F, -3.402823466e+38F);
// INIT PC1.2.1 0x00A026F0 XB1.2.1 ? PC1.2 0x00A0EFF0 PC1.1 0x009DC470 PC1.0 0x009CAE20 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3CBA4 XB1.2.1 ? PC1.2 0x00BA77AC PC1.1 0x00B625DC PC1.0 0x00B48974 XB1.0 ?. Name src: Gamebryo 1.2.2.6
const NiQuaternion NiQuatTransform::INVALID_ROTATE = NiQuaternion(
    -3.402823466e+38F, -3.402823466e+38F,
    -3.402823466e+38F, -3.402823466e+38F);
// GLOBAL PC1.2.1 0x00A79E10 XB1.2.1 ? PC1.2 0x00AA23E4 PC1.1 0x00A4E400 PC1.0 0x00A3D870 XB1.0 ?. Name src: Gamebryo 1.2.2.6
const float NiQuatTransform::INVALID_SCALE = -3.402823466e+38F;

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006CB3C0 XB1.2.1 0x826707B8 PC1.2 0x00966110 PC1.1 0x00723160 PC1.0 0x007233E0 XB1.0 ?.
void NiQuatTransform::Invert(NiQuatTransform& kDest) const
{
    if (!IsScaleValid())
    {
        kDest.SetScaleValid(false);
    }
    else
    {
        kDest.SetScale(1.0f / m_fScale);
    }

    if (!IsRotateValid())
    {
        kDest.SetRotateValid(false);
    }
    else
    {
        kDest.SetRotate(NiQuaternion::UnitInverse(m_kRotate));
    }

    if (!IsTranslateValid())
    {
        kDest.SetTranslateValid(false);
    }
    else
    {
        kDest.SetTranslate(-m_kTranslate);
    }
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006CB4D0 XB1.2.1 0x826708F0 PC1.2 0x00966220 PC1.1 0x00723250 PC1.0 0x007234D0 XB1.0 ?.
void NiQuatTransform::HierInvert(NiQuatTransform& kDest) const
{
    float fInvScale = 1.0f;
    if (!IsScaleValid())
    {
        kDest.SetScaleValid(false);
    }
    else
    {
        kDest.SetScale(1.0f / m_fScale);
        fInvScale = kDest.GetScale();
    }

    NiMatrix3 kInvRotate(NiMatrix3::IDENTITY);
    if (!IsRotateValid())
    {
        kDest.SetRotateValid(false);
    }
    else
    {
        kDest.SetRotate(NiQuaternion::UnitInverse(m_kRotate));
        kDest.GetRotate().ToRotation(kInvRotate);
    }

    if (!IsTranslateValid())
    {
        kDest.SetTranslateValid(false);
    }
    else
    {
        kDest.SetTranslate(fInvScale * (kInvRotate * -m_kTranslate));
    }
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006CB640 XB1.2.1 0x82670A80 PC1.2 0x00966390 PC1.1 0x007233B0 PC1.0 0x00723630 XB1.0 ?.
NiQuatTransform NiQuatTransform::HierApply(const NiQuatTransform& kTransform) const
{
    NiQuatTransform kDest;

    float fScale = 1.0f;
    if (!IsScaleValid() || !kTransform.IsScaleValid())
    {
        kDest.SetScaleValid(false);
    }
    else
    {
        kDest.SetScale(m_fScale * kTransform.GetScale());
        fScale = kDest.GetScale();
    }

    NiMatrix3 kRotate(NiMatrix3::IDENTITY);
    if (!IsRotateValid() || !kTransform.IsRotateValid())
    {
        kDest.SetRotateValid(false);
    }
    else
    {
        NiQuaternion kTempRot = m_kRotate * kTransform.GetRotate();
        kTempRot.Normalize();
        kDest.SetRotate(kTempRot);
        m_kRotate.ToRotation(kRotate);
    }

    if (!IsTranslateValid() || !kTransform.IsTranslateValid())
    {
        kDest.SetTranslateValid(false);
    }
    else
    {
        kDest.SetTranslate(m_kTranslate + fScale * (kRotate *
            kTransform.GetTranslate()));
    }

    return kDest;
}

// Name src: Gamebryo 1.2.2.6. Locals src: OR PDB.
// FUNCTION PC1.2.1 0x006CB820 XB1.2.1 0x82670CC8 PC1.2 0x00966570 PC1.1 0x00723590 PC1.0 0x00723810 XB1.0 ?.
NiQuatTransform NiQuatTransform::operator*(
    const NiQuatTransform& transform) const
{
    NiQuatTransform kDest;
    if (IsScaleValid() && transform.IsScaleValid())
        kDest.SetScale(transform.m_fScale * m_fScale);
    else
        kDest.m_fScale = -NI_INFINITY;
    if (IsRotateValid() && transform.IsRotateValid())
    {
        NiQuaternion kTempRot = m_kRotate * transform.m_kRotate;
        kTempRot.Normalize();
        kDest.SetRotate(kTempRot);
    }
    else
        kDest.m_kRotate.m_fX = -NI_INFINITY;
    if (IsTranslateValid() && transform.IsTranslateValid())
        kDest.SetTranslate(transform.m_kTranslate + m_kTranslate);
    else
        kDest.m_kTranslate.x = -NI_INFINITY;
    return kDest;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x006CE450 XB1.2.1 0x82673AD8 PC1.2 0x009691A0 PC1.1 0x00727780 PC1.0 0x007279D0 XB1.0 ?.
bool NiQuatTransform::operator==(
    const NiQuatTransform& other) const
{
    return m_kTranslate == other.m_kTranslate &&
        m_kRotate == other.m_kRotate &&
        m_fScale == other.m_fScale;
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006CB990 XB1.2.1 0x82670F18 PC1.2 0x009666E0 PC1.1 0x00723710 PC1.0 0x00723990 XB1.0 ?.
void NiQuatTransform::LoadBinary(NiStream& kStream)
{
    m_kTranslate.LoadBinary(kStream);
    m_kRotate.LoadBinary(kStream);
    NiStreamLoadBinary(kStream, m_fScale);

    if (kStream.GetFileVersion() < NiStream::GetVersion(10, 1, 0, 110))
    {
        NiBool bValid;
        NiStreamLoadBinary(kStream, bValid);
        SetTranslateValid(bValid != 0);
        NiStreamLoadBinary(kStream, bValid);
        SetRotateValid(bValid != 0);
        NiStreamLoadBinary(kStream, bValid);
        SetScaleValid(bValid != 0);
    }
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006CBA90 XB1.2.1 0x82670EA8 PC1.2 0x009667E0 PC1.1 0x00723810 PC1.0 0x00723A90 XB1.0 ?.
void NiQuatTransform::SaveBinary(NiStream& kStream)
{
    m_kTranslate.SaveBinary(kStream);
    m_kRotate.SaveBinary(kStream);
    NiStreamSaveBinary(kStream, m_fScale);
}

// Name & args src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x006CBAD0 XB1.2.1 0x82671040 PC1.2 0x00966820 PC1.1 0x00723850 PC1.0 0x00723AD0 XB1.0 ?.
void NiQuatTransform::GetViewerStrings(NiViewerStringsArray* pkStrings)
{
    pkStrings->Add(NiGetViewerString("NiQuatTransform"));
    if (IsTranslateValid())
        pkStrings->Add(m_kTranslate.GetViewerString("m_kTranslate"));
    if (IsRotateValid())
        pkStrings->Add(m_kRotate.GetViewerString("m_kRotate"));
    if (IsScaleValid())
        pkStrings->Add(NiGetViewerString("m_fScale", m_fScale));
}


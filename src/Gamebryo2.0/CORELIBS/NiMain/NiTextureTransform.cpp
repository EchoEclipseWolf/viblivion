// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiMain/NiTextureTransform.cpp).
#include <assert.h>
#include "Gamebryo2.0/CORELIBS/NiMain/NiStream.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTextureTransform.h"
#include <intrin.h>
#include <math.h>

// Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00703A30 XB1.2.1 ? PC1.2 0x008CF0D0 PC1.1 0x006F9550 PC1.0 0x006F9740 XB1.0 ?.
NiTextureTransform::NiTextureTransform() throw() :
    m_kTranslate(NiPoint2::ZERO), m_fRotate(0.0f),
        m_kScale(NiPoint2(1.0f, 1.0f)), m_kCenter(NiPoint2(0.5f, 0.5f)),
        m_bMatrixDirty(true), 
        m_eMethod(NiTextureTransform::MAYA_TRANSFORM)
{
}

// Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0072FF40 XB1.2.1 0x826288E8 PC1.2 0x00900210 PC1.1 0x00772770 PC1.0 0x007729F0 XB1.0 ?.
NiTextureTransform::NiTextureTransform(const NiPoint2& kTranslate,
    float fRotate, const NiPoint2& kScale, const NiPoint2& kCenter,
    TransformMethod eMethod)
{
    m_kTranslate = kTranslate;
    m_fRotate = fRotate;
    m_kScale = kScale;
    m_kCenter = kCenter;
    m_eMethod = eMethod;
    UpdateMatrix();
}

// Gamebryo's NiPoint2(float, float) constructor; NiPoint2 itself stays an aggregate here.
// Type location src: inferred.
struct NiPoint2Value : public NiPoint2
{
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiPoint2Value(float fX, float fY) { x = fX; y = fY; }
};

// Identity texture transform built at startup.
// INIT PC1.2.1 0x00A0A290 XB1.2.1 ? PC1.2 0x00A06410 PC1.1 0x009DF2F0 PC1.0 0x009CDCC0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3FF48 XB1.2.1 ? PC1.2 0x00BA4EC0 PC1.1 0x00B63B10 PC1.0 0x00B49E98 XB1.0 ?. Name src: inferred
NiTextureTransform g_kDefaultTextureTransform(NiPoint2Value(0.0f, 0.0f), 0.0f, NiPoint2Value(1.0f, 1.0f),
    NiPoint2Value(0.5f, 0.5f), NiTextureTransform::MAYA_TRANSFORM);

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
bool NiTextureTransform::operator==(
    const NiTextureTransform& other) const
{
    return m_fRotate == other.m_fRotate &&
        m_kTranslate == other.m_kTranslate &&
        m_kScale == other.m_kScale &&
        m_eMethod == other.m_eMethod &&
        m_kCenter == other.m_kCenter;
}

// Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
// FUNCTION PC1.2.1 0x0072FD80 XB1.2.1 ? PC1.2 0x00900050 PC1.1 0x007725F0 PC1.0 0x00772870 XB1.0 ?.
bool NiTextureTransform::operator!=(const NiTextureTransform &kXform) const
{
    return 
        m_fRotate != kXform.m_fRotate ||
        m_kTranslate != kXform.m_kTranslate ||
        m_kScale != kXform.m_kScale ||
        m_eMethod != kXform.m_eMethod ||
        m_kCenter != kXform.m_kCenter;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0072FF90 XB1.2.1 0x82628970 PC1.2 0x00900260 PC1.1 0x007727C0 PC1.0 0x00772A40 XB1.0 ?.
void NiTextureTransform::LoadBinary(NiStream& kStream)
{
    m_kTranslate.LoadBinary(kStream);
    m_kScale.LoadBinary(kStream);
    NiStreamLoadBinary(kStream, m_fRotate);

    NiStreamLoadEnum(kStream, m_eMethod);

    m_kCenter.LoadBinary(kStream);

    m_bMatrixDirty = true;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00730010 XB1.2.1 0x82628A08 PC1.2 0x009002E0 PC1.1 0x00772840 PC1.0 0x00772AC0 XB1.0 ?.
void NiTextureTransform::SaveBinary(NiStream& kStream)
{
    m_kTranslate.SaveBinary(kStream);
    m_kScale.SaveBinary(kStream);
    NiStreamSaveBinary(kStream, m_fRotate);

    NiStreamSaveEnum(kStream, m_eMethod);

    m_kCenter.SaveBinary(kStream);
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0072FDF0 XB1.2.1 ? PC1.2 0x009000C0 PC1.1 0x00772660 PC1.0 0x007728E0 XB1.0 ?.
void NiTextureTransform::UpdateMatrix() const
{
    float fCos = NiCos(m_fRotate);
    float fSin = NiSin(m_fRotate);
    
    switch (m_eMethod)
    {
    case MAX_TRANSFORM:
    
        // This is the matrix solution use to create the
        // mathmatical solution. The commented out code was used
        // to validate the mathmatical solutions. When we are confident
        // of the solution this can be removed.
        
        /*
        NiMatrix3 kRotMatrix;
        kRotMatrix.MakeZRotation(m_fRotate);

        NiMatrix3 kScale;
        kScale.SetRow(0, m_kScale.x, 0.0f, 0.0f);
        kScale.SetRow(1, 0.0f, m_kScale.y, 0.0f);
        kScale.SetRow(2, 0.0f, 0.0f, 1.0f);

        NiMatrix3 kTranslate;
        kTranslate.SetRow(0, 1.0f, 0.0f, -m_kTranslate.x);
        kTranslate.SetRow(1, 0.0f, 1.0f, m_kTranslate.y);
        kTranslate.SetRow(2, 0.0f, 0.0f, 1.0f);

        NiMatrix3 kCenter;
        kCenter.SetRow(0, 1.0f, 0.0f, m_kCenter.x);
        kCenter.SetRow(1, 0.0f, 1.0f, m_kCenter.y);
        kCenter.SetRow(2, 0.0f, 0.0f, 1.0f);

        NiMatrix3 kBack;
        kBack.SetRow(0, 1.0f, 0.0f, -m_kCenter.x);
        kBack.SetRow(1, 0.0f, 1.0f, -m_kCenter.y);
        kBack.SetRow(2, 0.0f, 0.0f, 1.0f);

        NiMatrix3 kFinal = kCenter * kScale * kRotMatrix * kTranslate * kBack ;
        */   

        // This is the behavior in Max
        m_kMatrix.SetCol(0, m_kScale.x * fCos, m_kScale.y * -fSin, 0.0f);
        m_kMatrix.SetCol(1, m_kScale.x * fSin, m_kScale.y * fCos, 0.0f);
        m_kMatrix.SetCol(2,
            m_kCenter.x + m_kScale.x *
            (fCos * (-m_kCenter.x - m_kTranslate.x) + 
            fSin * (-m_kCenter.y + m_kTranslate.y)),
            m_kCenter.y + m_kScale.y * 
            (-fSin * (-m_kCenter.x - m_kTranslate.x) + 
            fCos * (-m_kCenter.y + m_kTranslate.y)), 1.0f);

        break;
    case MAYA_TRANSFORM:
        // This is the matrix solution use to create the
        // mathmatical solution. The commented out code was used
        // to validate the mathmatical solutions. When we are confident
        // of the solution this can be removed.

/*
        NiMatrix3 kRotMatrix;
        kRotMatrix.MakeZRotation(-m_fRotate);

        NiMatrix3 kScale;
        kScale.SetRow(0, m_kScale.x, 0.0f, 0.0f);
        kScale.SetRow(1, 0.0f, m_kScale.y, 0.0f);
        kScale.SetRow(2, 0.0f, 0.0f, 1.0f);

        NiMatrix3 kTranslate;
        kTranslate.SetRow(0, 1.0f, 0.0f, m_kTranslate.x);
        kTranslate.SetRow(1, 0.0f, 1.0f, m_kTranslate.y);
        kTranslate.SetRow(2, 0.0f, 0.0f, 1.0f);

        NiMatrix3 kCenter;
        kCenter.SetRow(0, 1.0f, 0.0f, m_kCenter.x);
        kCenter.SetRow(1, 0.0f, 1.0f, m_kCenter.y);
        kCenter.SetRow(2, 0.0f, 0.0f, 1.0f);

        NiMatrix3 kBack;
        kBack.SetRow(0, 1.0f, 0.0f, -m_kCenter.x);
        kBack.SetRow(1, 0.0f, 1.0f, -m_kCenter.y);
        kBack.SetRow(2, 0.0f, 0.0f, 1.0f);

            NiMatrix3 kFromMaya;
            kFromMaya.SetRow(0, 1.0f,  0.0f, 0.0f);
            kFromMaya.SetRow(1, 0.0f, -1.0f, 1.0f);
            kFromMaya.SetRow(2, 0.0f,  0.0f,  1.0f);

            m_kMatrix =  kCenter * kRotMatrix * kBack * kFromMaya * 
                kTranslate * kScale;
*/

        // Mathmatical solution
        m_kMatrix.SetCol(0, fCos * m_kScale.x, fSin * m_kScale.x, 0.0f);
        m_kMatrix.SetCol(1, -fSin * m_kScale.y, fCos * m_kScale.y, 0.0f);
        m_kMatrix.SetCol(2, ((m_kTranslate.x - m_kCenter.x) * fCos) + 
            ((m_kTranslate.y - m_kCenter.y) * -fSin) + m_kCenter.x, 
            ((m_kTranslate.x - m_kCenter.x) * fSin) + 
            ((m_kTranslate.y - m_kCenter.y) * fCos) + m_kCenter.y, 1.0f);
        break;
    default:
        assert(false); // you should never get here
    }

    m_bMatrixDirty = false;
}


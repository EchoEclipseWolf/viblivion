// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiMain/NiTextureTransform.h).
#ifndef GAMEBRYO_NITEXTURETRANSFORM_H
#define GAMEBRYO_NITEXTURETRANSFORM_H

#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint2.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMatrix3.h"

class NiStream;

// CLASS NiTextureTransform. Name src: Gamebryo 1.2.2.6
// TUs whose `new NiTextureTransform` carries no EH frame define this to
// __declspec(nothrow) before inclusion.

// Type location src: OR PDB.
class NiTextureTransform
{
public:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiPoint2 GetCenter() const { return m_kCenter; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetCenter(const NiPoint2& kCenter) { m_bMatrixDirty = m_bMatrixDirty || (m_kCenter != kCenter); m_kCenter = kCenter; }
    // Type location src: OR PDB.
    enum TransformMethod { MAYA_TRANSFORM = 0, MAX_TRANSFORM = 1 };

    // Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00703A30 XB1.2.1 ? PC1.2 0x008CF0D0 PC1.1 0x006F9550 PC1.0 0x006F9740 XB1.0 ?.
    NiTextureTransform() throw();
    // Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0072FF40 XB1.2.1 0x826288E8 PC1.2 0x00900210 PC1.1 0x00772770 PC1.0 0x007729F0 XB1.0 ?.
    NiTextureTransform(const NiPoint2& kTranslate, float fRotate,
        const NiPoint2& kScale, const NiPoint2& kCenter,
        TransformMethod eMethod);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0072FF90 XB1.2.1 0x82628970 PC1.2 0x00900260 PC1.1 0x007727C0 PC1.0 0x00772A40 XB1.0 ?.
    void LoadBinary(NiStream& stream);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00730010 XB1.2.1 0x82628A08 PC1.2 0x009002E0 PC1.1 0x00772840 PC1.0 0x00772AC0 XB1.0 ?.
    void SaveBinary(NiStream& kStream);
    bool operator==(const NiTextureTransform& xform) const;
    bool operator!=(const NiTextureTransform& xform) const;

    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0076C710 XB1.2.1 0x82628750 PC1.2 0x008A5720 PC1.1 0x006D13C0 PC1.0 0x006D1390 XB1.0 ?.
    const NiMatrix3* GetMatrix() const
    {
        // Recompute the Matrix
        if (m_bMatrixDirty)
        {
            UpdateMatrix();
        }

        return &m_kMatrix;
    }

    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiPoint2 GetTranslate() const { return m_kTranslate; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiPoint2 GetScale() const { return m_kScale; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    float GetRotate() const { return m_fRotate; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    TransformMethod GetTransformMethod() const { return m_eMethod; }
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006D6A40 XB1.2.1 ? PC1.2 0x00973100 PC1.1 0x00776B20 PC1.0 0x00776DB0 XB1.0 ?.
    void SetTranslate(const NiPoint2& kTranslate);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006D6AD0 XB1.2.1 ? PC1.2 0x00973190 PC1.1 0x00776BB0 PC1.0 0x00776E40 XB1.0 ?.
    void SetScale(const NiPoint2& kScale);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006D6A90 XB1.2.1 ? PC1.2 0x00973150 PC1.1 0x00776B70 PC1.0 0x00776E00 XB1.0 ?.
    void SetRotate(float fRotate);

protected:
    NiPoint2 m_kTranslate;       // 00. Name src: Gamebryo 1.2.2.6
    float m_fRotate;             // 08. Name src: Gamebryo 1.2.2.6
    NiPoint2 m_kScale;           // 0C. Name src: Gamebryo 1.2.2.6
    NiPoint2 m_kCenter;          // 14. Name src: Gamebryo 1.2.2.6
    mutable bool m_bMatrixDirty; // 1C. Name src: Gamebryo 1.2.2.6
    mutable NiMatrix3 m_kMatrix; // 20. Name src: Gamebryo 1.2.2.6
    TransformMethod m_eMethod;   // 44. Name src: Gamebryo 1.2.2.6

    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0072FDF0 XB1.2.1 ? PC1.2 0x009000C0 PC1.1 0x00772660 PC1.0 0x007728E0 XB1.0 ?.
    void UpdateMatrix() const;

public:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetTransformMethod(TransformMethod eMethod);

    // Name src: OR PDB. Body: Gamebryo 2.3 donor.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void MakeIdentity();
};

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiTextureTransform::SetTransformMethod(TransformMethod eMethod)
{
    m_bMatrixDirty = m_bMatrixDirty || (m_eMethod != eMethod);
    m_eMethod = eMethod;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006D6A40 XB1.2.1 ? PC1.2 0x00973100 PC1.1 0x00776B20 PC1.0 0x00776DB0 XB1.0 ?.
inline void NiTextureTransform::SetTranslate(const NiPoint2& kTranslate)
{
    m_bMatrixDirty = m_bMatrixDirty || (m_kTranslate != kTranslate);
    m_kTranslate = kTranslate;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006D6A90 XB1.2.1 ? PC1.2 0x00973150 PC1.1 0x00776B70 PC1.0 0x00776E00 XB1.0 ?.
inline void NiTextureTransform::SetRotate(float fRotate)
{
    m_bMatrixDirty = m_bMatrixDirty || (m_fRotate != fRotate);
    m_fRotate = fRotate;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006D6AD0 XB1.2.1 ? PC1.2 0x00973190 PC1.1 0x00776BB0 PC1.0 0x00776E40 XB1.0 ?.
inline void NiTextureTransform::SetScale(const NiPoint2& kScale)
{
    m_bMatrixDirty = m_bMatrixDirty || (m_kScale != kScale);
    m_kScale = kScale;
}

// Name src: OR PDB. Body: Gamebryo 2.3 donor.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiTextureTransform::MakeIdentity()
{
    m_kTranslate.x = 0.0f;
    m_kTranslate.y = 0.0f;

    m_kScale.x = 1.0f;
    m_kScale.y = 1.0f;

    m_fRotate = 0.0f;

    m_kCenter.x = 0.5f;
    m_kCenter.y = 0.5f;

    m_eMethod = NiTextureTransform::MAYA_TRANSFORM;

    m_bMatrixDirty = true;
}

#endif

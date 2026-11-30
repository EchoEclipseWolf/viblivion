// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiAnimation/NiTCBRotKey.h).
#ifndef NITCBROTKEY_H
#define NITCBROTKEY_H

#include "Gamebryo2.0/CORELIBS/NiAnimation/NiRotKey.h"

// Type location src: OR PDB.
class NiTCBRotKey : public NiRotKey
{
    NiDeclareAnimationStream;
public:
    // construction
    // Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006C0AD0 XB1.2.1 ? PC1.2 0x0095AC70 PC1.1 0x006EAEE0 PC1.0 0x006EE1F0 XB1.0 ?.
    NiTCBRotKey ();
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiTCBRotKey (float fTime, float fAngle, const NiPoint3& axis);
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiTCBRotKey (float fTime, const NiQuaternion& quat);
    
    // attributes
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetTension (float fTension);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetContinuity (float fContinuity);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetBias (float fBias);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    float GetTension () const;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    float GetContinuity () const;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    float GetBias () const;
    
protected:
    // interpolation
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006C0C40 XB1.2.1 0x82661450 PC1.2 0x0095C190 PC1.1 0x006EE1C0 PC1.0 0x006EE350 XB1.0 ?.
    void CalculateDVals (const NiTCBRotKey* pPrev, const NiTCBRotKey* pNext);

    float m_fTension;  // Name src: Gamebryo 1.2.2.6
    float m_fContinuity;  // Name src: Gamebryo 1.2.2.6
    float m_fBias;  // Name src: Gamebryo 1.2.2.6

    // Intermediate quaternion values and angles used for interpolation.
    NiQuaternion m_A;  // Name src: Gamebryo 1.2.2.6
    NiQuaternion m_B;  // Name src: Gamebryo 1.2.2.6
};

// Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006C0AD0 XB1.2.1 ? PC1.2 0x0095AC70 PC1.1 0x006EAEE0 PC1.0 0x006EE1F0 XB1.0 ?.
inline NiTCBRotKey::NiTCBRotKey ()
{
    // for streaming, members will be filled in by LoadBinary
}
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline NiTCBRotKey::NiTCBRotKey (float fTime, float fAngle,
    const NiPoint3& axis)
    :
    NiRotKey(fTime,fAngle,axis)
{
    // additional members filled in by FillDerivedVals
}
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline NiTCBRotKey::NiTCBRotKey (float fTime, const NiQuaternion& quat)
    :
    NiRotKey(fTime,quat)
{
    // additional members filled in by FillDerivedVals
}
// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiTCBRotKey::SetTension (float fTension)
{
    m_fTension = fTension;
}
// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiTCBRotKey::SetContinuity (float fContinuity)
{
    m_fContinuity = fContinuity;
}
// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiTCBRotKey::SetBias (float fBias)
{
    m_fBias = fBias;
}
// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline float NiTCBRotKey::GetTension () const
{
    return m_fTension;
}
// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline float NiTCBRotKey::GetContinuity () const
{
    return m_fContinuity;
}
// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline float NiTCBRotKey::GetBias () const
{
    return m_fBias;
}

#endif

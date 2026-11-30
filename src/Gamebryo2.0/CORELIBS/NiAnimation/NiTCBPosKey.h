// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiAnimation/NiTCBPosKey.h).
#ifndef NITCBPOSKEY_H
#define NITCBPOSKEY_H

#include "Gamebryo2.0/CORELIBS/NiAnimation/NiPosKey.h"

// Type location src: OR PDB.
class NiTCBPosKey : public NiPosKey
{
    NiDeclareAnimationStream;
public:
    // construction
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiTCBPosKey ();
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiTCBPosKey (float fTime, const NiPoint3& pos, float fTension,
        float fContinuity, float fBias);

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

    // *** begin NDL internal use only ***

    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006BFF30 XB1.2.1 0x826608C0 PC1.2 0x0095B4B0 PC1.1 0x006ED600 PC1.0 0x006ED780 XB1.0 ?.
    void CalculateDVals (const NiPoint3& ptSub1, const NiPoint3& ptPlus1,
        float fPreLen, float fNextLen);

    // *** end NDL internal use only ***

protected:
    float m_fTension;  // Name src: Gamebryo 1.2.2.6
    float m_fContinuity;  // Name src: Gamebryo 1.2.2.6
    float m_fBias;  // Name src: Gamebryo 1.2.2.6

    // DS and DD hold the first derivative information defined by
    // the tension, continuity, and bias parameters.
    NiPoint3 m_DS;  // Name src: Gamebryo 1.2.2.6
    NiPoint3 m_DD;  // Name src: Gamebryo 1.2.2.6

    // A & B are calculated and stored for use with this interpolant
    // and the interpolant to the "right", i.e. the next interpolant 
    // specified at a non-decreasing time value.  In doing this, A & B
    // can be calculated once, rather than each time interpolation
    // is done using the two keys in question.
    NiPoint3 m_A;  // Name src: Gamebryo 1.2.2.6
    NiPoint3 m_B;  // Name src: Gamebryo 1.2.2.6
};

// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline NiTCBPosKey::NiTCBPosKey ()
{
}
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline NiTCBPosKey::NiTCBPosKey (float fTime, const NiPoint3& pos,
    float fTension, float fContinuity, float fBias)
    :
    NiPosKey(fTime,pos)
{
    m_fTension = fTension;
    m_fContinuity = fContinuity;
    m_fBias = fBias;
}
// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiTCBPosKey::SetTension (float fTension)
{
    m_fTension = fTension;
}
// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiTCBPosKey::SetContinuity (float fContinuity)
{
    m_fContinuity = fContinuity;
}
// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiTCBPosKey::SetBias (float fBias)
{
    m_fBias = fBias;
}
// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline float NiTCBPosKey::GetTension () const
{
    return m_fTension;
}
// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline float NiTCBPosKey::GetContinuity () const
{
    return m_fContinuity;
}
// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline float NiTCBPosKey::GetBias () const
{
    return m_fBias;
}

#endif

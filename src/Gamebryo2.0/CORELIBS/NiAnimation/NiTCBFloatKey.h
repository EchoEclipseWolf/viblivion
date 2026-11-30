// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiAnimation/NiTCBFloatKey.h).
#ifndef NITCBFLOATKEY_H
#define NITCBFLOATKEY_H

#include "Gamebryo2.0/CORELIBS/NiAnimation/NiFloatKey.h"

// Type location src: OR PDB.
class NiTCBFloatKey : public NiFloatKey
{
    NiDeclareAnimationStream;
public:
    // construction
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiTCBFloatKey ();
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiTCBFloatKey (float fTime, float fValue, float fTension,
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
    
protected:
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006C1550 XB1.2.1 ? PC1.2 0x0095CA70 PC1.1 0x006EEA60 PC1.0 0x006EEBC0 XB1.0 ?.
    static void CalculateDVals (NiTCBFloatKey& result, float fValSub1,
        float fValPlus1, float fPreLen, float fNextLen);

    float m_fTension;  // Name src: Gamebryo 1.2.2.6
    float m_fContinuity;  // Name src: Gamebryo 1.2.2.6
    float m_fBias;  // Name src: Gamebryo 1.2.2.6

    // DS and DD hold the first derivative information defined by
    // the tension, continuity, and bias parameters.
    float m_fDS;  // Name src: Gamebryo 1.2.2.6
    float m_fDD;  // Name src: Gamebryo 1.2.2.6
};

// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline NiTCBFloatKey::NiTCBFloatKey ()
{
}
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline NiTCBFloatKey::NiTCBFloatKey (float fTime, float fValue,
    float fTension, float fContinuity, float fBias)
    :
    NiFloatKey(fTime,fValue)
{
    m_fTension = fTension;
    m_fContinuity = fContinuity;
    m_fBias = fBias;
}
// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiTCBFloatKey::SetTension (float fTension)
{
    m_fTension = fTension;
}
// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiTCBFloatKey::SetContinuity (float fContinuity)
{
    m_fContinuity = fContinuity;
}
// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiTCBFloatKey::SetBias (float fBias)
{
    m_fBias = fBias;
}
// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline float NiTCBFloatKey::GetTension () const
{
    return m_fTension;
}
// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline float NiTCBFloatKey::GetContinuity () const
{
    return m_fContinuity;
}
// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline float NiTCBFloatKey::GetBias () const
{
    return m_fBias;
}

#endif

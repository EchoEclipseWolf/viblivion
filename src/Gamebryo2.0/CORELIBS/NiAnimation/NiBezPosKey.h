// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiAnimation/NiBezPosKey.h).
#ifndef NIBEZPOSKEY_H
#define NIBEZPOSKEY_H

#include "Gamebryo2.0/CORELIBS/NiAnimation/NiPosKey.h"

// Type location src: OR PDB.
class NiBezPosKey : public NiPosKey
{
    NiDeclareAnimationStream;
public:
    // construction
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiBezPosKey ();
    // FUNCTION PC1.2.1 F0x0060D0A0 XB1.2.1 ? PC1.2 F0x009569D0 PC1.1 F0x005287E0 PC1.0 F0x00463110 XB1.0 ?.
    ~NiBezPosKey () {}
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiBezPosKey (float fTime, const NiPoint3& pos, const NiPoint3& inTan,
        const NiPoint3& outTan);

    // attributes
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetInTan (const NiPoint3& inTan);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetOutTan (const NiPoint3& outTan);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    const NiPoint3& GetInTan () const;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    const NiPoint3& GetOutTan () const;
    
protected:
    NiPoint3 m_InTan;  // Name src: Gamebryo 1.2.2.6
    NiPoint3 m_OutTan;  // Name src: Gamebryo 1.2.2.6

    // A & B are calculated and stored for use with this interpolant
    // and the interpolant to the "right", i.e. the next interpolant 
    // specified at a non-decreasing time value.  In doing this, A & B
    // can be calculated once, rather than each time interpolation
    // is done using the two keys in question.
    NiPoint3 m_A;  // Name src: Gamebryo 1.2.2.6
    NiPoint3 m_B;  // Name src: Gamebryo 1.2.2.6
};

// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline NiBezPosKey::NiBezPosKey ()
{
}
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline NiBezPosKey::NiBezPosKey (float fTime, const NiPoint3& pos,
    const NiPoint3& inTan, const NiPoint3& outTan)
    :
    NiPosKey(fTime,pos), m_InTan(inTan), m_OutTan(outTan)
{
}
// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiBezPosKey::SetInTan (const NiPoint3& inTan)
{
    m_InTan = inTan;
}
// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiBezPosKey::SetOutTan (const NiPoint3& outTan)
{
    m_OutTan = outTan;
}
// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline const NiPoint3 &NiBezPosKey::GetInTan () const
{
    return m_InTan;
}
// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline const NiPoint3 &NiBezPosKey::GetOutTan () const
{
    return m_OutTan;
}

#endif

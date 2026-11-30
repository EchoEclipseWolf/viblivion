// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiAnimation/NiBezFloatKey.h).
#ifndef NIBEZFLOATKEY_H
#define NIBEZFLOATKEY_H

#include "Gamebryo2.0/CORELIBS/NiAnimation/NiFloatKey.h"

// Type location src: OR PDB.
class NiBezFloatKey : public NiFloatKey
{
    NiDeclareAnimationStream;
public:
    // construction
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiBezFloatKey ();
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiBezFloatKey (float fTime, float fVal, float fInTan, float fOutTan);
    
    // attributes
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetInTan (float fInTan);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetOutTan (float fOutTan);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    float GetInTan () const;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    float GetOutTan () const;

protected:
    float m_fInTan;  // Name src: Gamebryo 1.2.2.6
    float m_fOutTan;  // Name src: Gamebryo 1.2.2.6
};

// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline NiBezFloatKey::NiBezFloatKey (float fTime, float fVal, float fInTan,
    float fOutTan)
    :
    NiFloatKey(fTime,fVal)
{
    m_fInTan = fInTan;
    m_fOutTan = fOutTan;
}
// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiBezFloatKey::SetInTan (float fInTan)
{
    m_fInTan = fInTan;
}
// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiBezFloatKey::SetOutTan (float fOutTan)
{
    m_fOutTan = fOutTan;
}
// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline float NiBezFloatKey::GetInTan () const
{
    return m_fInTan;
}
// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline float NiBezFloatKey::GetOutTan () const
{
    return m_fOutTan;
}

// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline NiBezFloatKey::NiBezFloatKey()
{
}

#endif

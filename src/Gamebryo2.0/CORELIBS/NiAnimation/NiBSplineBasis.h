// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiAnimation/NiBSplineBasis.h).
#ifndef GAMEBRYO_NIBSPLINEBASIS_H
#define GAMEBRYO_NIBSPLINEBASIS_H

#include "Gamebryo2.0/CORELIBS/NiMain/NiStream.h"

// Cubic open-uniform B-spline basis.
// Type location src: FNV PDB.
// CLASS NiBSplineBasis. Name src: Gamebryo 1.2.2.6
template <class Real, int Degree>
class NiBSplineBasis
{
public:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    int GetQuantity() const { return m_iQuantity; }
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiBSplineBasis()
        : m_iQuantity(0), m_fLastTime(-1.0f), m_iMin(0), m_iMax(3)
    {
    }

    void Compute(float time, int& minIndex, int& maxIndex) const;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    float GetValue(int index) const { return m_afValue[index]; }

    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void LoadBinary(NiStream& kStream) { NiStreamLoadBinary(kStream, m_iQuantity); }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SaveBinary(NiStream& kStream) { NiStreamSaveBinary(kStream, m_iQuantity); }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool IsEqual(const NiBSplineBasis& kBasis) const { return m_iQuantity == kBasis.m_iQuantity; }

    int m_iQuantity;  // Name src: Gamebryo 1.2.2.6
    mutable float m_afValue[4];  // Name src: Gamebryo 1.2.2.6
    mutable float m_fLastTime;  // Name src: Gamebryo 1.2.2.6
    mutable int m_iMin;  // Name src: Gamebryo 1.2.2.6
    mutable int m_iMax;  // Name src: Gamebryo 1.2.2.6
};

template <>
void NiBSplineBasis<float, 3>::Compute(float time, int& minIndex, int& maxIndex) const;

#endif

// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiAnimation/NiInterpScalar.cpp).
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiAnimationPCH.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiInterpScalar.h"

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006D3690 XB1.2.1 0x82694450 PC1.2 0x0096DE20 PC1.1 0x007735A0 PC1.0 0x00773840 XB1.0 ?.
float NiInterpScalar::Linear(float fTime, float fP, float fQ)
{
    return fP*(1-fTime) + fQ*fTime;
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006D36B0 XB1.2.1 ? PC1.2 0x0096DE40 PC1.1 0x007735C0 PC1.0 0x00773860 XB1.0 ?.
float NiInterpScalar::Bezier(float fTime, float fP, float fDP, float fQ, float fDQ)
{
    // A = 3(X1 - X0) - (T1 + 2T0)
    float A = 3*(fQ-fP)-(fDQ+2*fDP);

    // B = (T0 + T1) - 2(X1 - X0)
    float B = fDP+fDQ-2*(fQ-fP);

    return fP+(fDP+(A+B*fTime)*fTime)*fTime;
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x006D36B0 XB1.2.1 ? PC1.2 F0x0096DE40 PC1.1 F0x007735C0 PC1.0 F0x00773860 XB1.0 ?.
float NiInterpScalar::TCB(float fTime, float fP, float fPDD, float fQ, float fQDS)
{
    float A = 3 * (fQ - fP) - (fQDS + 2 * fPDD);
    float B = fPDD + fQDS - 2 * (fQ - fP);
    return fP + (fPDD + (A + B * fTime) * fTime) * fTime;
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006D3720 XB1.2.1 ? PC1.2 0x0096DEB0 PC1.1 0x00773610 PC1.0 0x007738B0 XB1.0 ?.
void NiInterpScalar::AdjustBezier(float fLastValue, float fLastTime, float& fLastOut, float fNextValue, float fNextTime, float& fNextIn, float fNewTime, float fNewValue, float& fNewIn, float& fNewOut)
{
    // Find the coefficients of a cubic polynomial that fits the given 
    // values and slopes.

    float fOldDeltaX = fNextValue - fLastValue;
    float fOldDeltaT = fNextTime - fLastTime;
    float fNewDeltaTA = fNewTime - fLastTime;
    float fNewDeltaTB = fNextTime - fNewTime;

    // calculate normalized time
    float t = fNewDeltaTA / fOldDeltaT;
    
    float a = -2.0f * fOldDeltaX + fLastOut + fNextIn;
    float b = 3.0f * fOldDeltaX - 2.0f * fLastOut - fNextIn;

    // calculate tangent
    fNewIn = (((3.0f * a * t + 2.0f * b) * t + fLastOut) / fOldDeltaT);

    // normalize in and out
    fNewOut = fNewIn * fNewDeltaTB;
    fNewIn *= fNewDeltaTA;

    // renormalize last and next tangents

    fLastOut *= fNewDeltaTA / fOldDeltaT;
    fNextIn *= fNewDeltaTB / fOldDeltaT;
}

// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiAnimation/NiInterpScalar.h).
#ifndef GAMEBRYO_NIINTERPSCALAR_H
#define GAMEBRYO_NIINTERPSCALAR_H

// Type location src: OR PDB.
// CLASS NiInterpScalar. Name src: Gamebryo 1.2.2.6
class NiInterpScalar
{
public:
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006D3690 XB1.2.1 0x82694450 PC1.2 0x0096DE20 PC1.1 0x007735A0 PC1.0 0x00773840 XB1.0 ?.
    static float Linear(float fTime, float fP, float fQ);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006D36B0 XB1.2.1 ? PC1.2 0x0096DE40 PC1.1 0x007735C0 PC1.0 0x00773860 XB1.0 ?.
    static float Bezier(float fTime, float fP, float fDP, float fQ, float fDQ);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x006D36B0 XB1.2.1 ? PC1.2 F0x0096DE40 PC1.1 F0x007735C0 PC1.0 F0x00773860 XB1.0 ?.
    static float TCB(float fTime, float fP, float fPDD, float fQ, float fQDS);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006D3720 XB1.2.1 ? PC1.2 0x0096DEB0 PC1.1 0x00773610 PC1.0 0x007738B0 XB1.0 ?.
    static void AdjustBezier(float fLastValue, float fLastTime, float& fLastOut,
        float fNextValue, float fNextTime, float& fNextIn, float fNewTime,
        float fNewValue, float& fNewIn, float& fNewOut);
};

#endif

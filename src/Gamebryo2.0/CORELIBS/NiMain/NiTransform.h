// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiMain/NiTransform.h).
#ifndef GAMEBRYO_NITRANSFORM_H
#define GAMEBRYO_NITRANSFORM_H

#include "Gamebryo2.0/CORELIBS/NiMain/NiMatrix3.h"
#include "Types.h"

// Gamebryo's affine transform is a 3x3 rotation, translation, and scale.
// Type location src: OR PDB.
// CLASS NiTransform. Name src: Gamebryo 1.2.2.6
class NiTransform
{
public:
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00718A50 XB1.2.1 0x8260BBC0 PC1.2 0x008E4430 PC1.1 0x00730380 PC1.0 0x00730590 XB1.0 ?.
    void MakeIdentity();
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00718B70 XB1.2.1 0x8260BDB0 PC1.2 0x008E4550 PC1.1 0x007304A0 PC1.0 0x007306B0 XB1.0 ?.
    void LoadBinary(NiStream& stream);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00718BB0 XB1.2.1 0x8260BE20 PC1.2 0x008E4590 PC1.1 0x007304E0 PC1.0 0x007306F0 XB1.0 ?.
    void SaveBinary(NiStream& stream);
    bool operator!=(const NiTransform& xform) const;
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00718A80 XB1.2.1 0x8260BC20 PC1.2 0x008E4460 PC1.1 0x007303B0 PC1.0 0x007305C0 XB1.0 ?.
    void Invert(NiTransform& kDest) const;
    // Name src: Gamebryo 1.2.2.6. Locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0053D7A0 XB1.2.1 0x82293AC8 PC1.2 0x0053D810 PC1.1 0x00531E60 PC1.0 0x00532410 XB1.0 ?.
    NiTransform operator*(const NiTransform& xform) const;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x0053D4B0 XB1.2.1 0x82293A38 PC1.2 0x0053D520 PC1.1 0x00531E00 PC1.0 0x005323B0 XB1.0 ?.
    NiPoint3 operator*(const NiPoint3& kPoint) const;

    NiMatrix3 m_Rotate;  // Name src: Gamebryo 1.2.2.6
    NiPoint3 m_Translate;  // Name src: Gamebryo 1.2.2.6
    float m_fScale;  // Name src: Gamebryo 1.2.2.6
};

#endif

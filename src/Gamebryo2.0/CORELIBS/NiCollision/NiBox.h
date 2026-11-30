// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiCollision/NiBox.h).
#ifndef GAMEBRYO_NIBOX_H
#define GAMEBRYO_NIBOX_H

#include "Gamebryo2.0/CORELIBS/NiCollision/NiBoundingVolume.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint3.h"

class NiStream;

// Type location src: OR PDB.
// CLASS NiBox. Name src: Gamebryo 1.2.2.6
class NiBox
{
public:
    // Name src: Gamebryo 2.3.0.1. Args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0096E980 XB1.2.1 0x8289AF70 PC1.2 0x006CFC60 PC1.1 0x006B5550 PC1.0 0x006B53C0 XB1.0 ?.
    void CreateFromData(unsigned short usQuantity, const NiPoint3* pkVertex);
    bool operator==(const NiBox& kBox) const;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool operator!=(const NiBox& box) const { return !(*this == box); }
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (NiStreamLoadBinary -> NiStreamLoadFloats).
    // FUNCTION PC1.2.1 0x0096F020 XB1.2.1 0x8289B5A8 PC1.2 0x006D0340 PC1.1 0x006B5BE0 PC1.0 0x006B5A50 XB1.0 ?.
    void LoadBinary(NiStream& kStream);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (NiStreamSaveBinary -> NiStreamSaveFloats).
    // FUNCTION PC1.2.1 0x0096F060 XB1.2.1 0x8289B618 PC1.2 0x006D0380 PC1.1 0x006B5C30 PC1.0 0x006B5AA0 XB1.0 ?.
    void SaveBinary(NiStream& kStream);

    NiPoint3 m_kCenter;  // Name src: Gamebryo 1.2.2.6
    NiPoint3 m_akAxis[3];  // Name src: Gamebryo 1.2.2.6
    float m_afExtent[3];  // Name src: Gamebryo 1.2.2.6

    // Name src: OR PDB. Body: Gamebryo 2.3 donor.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiPoint3 GetPoint(float fP0, float fP1, float fP2) const;
};

// Name src: OR PDB. Body: Gamebryo 2.3 donor.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline NiPoint3 NiBox::GetPoint(float fP0, float fP1, float fP2) const
{
    // to be in kBox, need |fPi| <= m_afExtent[i]
    return m_kCenter + (fP0 * m_akAxis[0]) + (fP1 * m_akAxis[1]) 
        + (fP2 * m_akAxis[2]);
}

#endif

// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiCollision/NiSphere.cpp).
#include "Gamebryo2.0/CORELIBS/NiCollision/NiCollisionPCH.h"
#include "Gamebryo2.0/CORELIBS/NiCollision/NiSphere.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStream.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTransform.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiViewerStrings.h"
#include "Gamebryo2.0/CORELIBS/NiSystem/NiSystem.h"
#include <string.h>

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 F0x0073B770 XB1.2.1 ? PC1.2 F0x009582F0 PC1.1 F0x00616C30 PC1.0 F0x006BBAD0 XB1.0 ?.
bool NiSphere::operator==(const NiSphere& sphere) const
{
    return m_kCenter.x == sphere.m_kCenter.x &&
        m_kCenter.y == sphere.m_kCenter.y &&
        m_kCenter.z == sphere.m_kCenter.z &&
        m_fRadius == sphere.m_fRadius;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00975DB0 XB1.2.1 ? PC1.2 0x006D7240 PC1.1 0x006BBC60 PC1.0 F0x0072A490 XB1.0 ?.
void NiSphere::LoadBinary(NiStream& kStream)
{
    m_kCenter.LoadBinary(kStream);
    NiStreamLoadBinary(kStream, m_fRadius);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00975DD0 XB1.2.1 ? PC1.2 0x006D7260 PC1.1 F0x006BBC60 PC1.0 F0x0072A490 XB1.0 ?.
void NiSphere::SaveBinary(NiStream& kStream)
{
    m_kCenter.SaveBinary(kStream);
    NiStreamSaveBinary(kStream, m_fRadius);
}

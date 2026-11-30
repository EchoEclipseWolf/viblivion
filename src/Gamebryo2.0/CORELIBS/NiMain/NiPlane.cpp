// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiMain/NiPlane.cpp).
#include "Gamebryo2.0/CORELIBS/NiMain/NiPlane.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStream.h"

// Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00716DB0 XB1.2.1 ? PC1.2 0x008E2720 PC1.1 0x0072A140 PC1.0 0x0072A390 XB1.0 ?.
NiPlane::NiPlane()
{
    m_kNormal = NiPoint3::ZERO;
    m_fConstant = 0.0f;
}

// Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00716DE0 XB1.2.1 ? PC1.2 0x008E2750 PC1.1 0x0072A170 PC1.0 0x0072A3C0 XB1.0 ?.
NiPlane::NiPlane(const NiPoint3& kNormal, float fConstant)
{
    m_kNormal = kNormal;
    m_fConstant = fConstant;
}

// Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00716E00 XB1.2.1 ? PC1.2 0x008E2770 PC1.1 0x0072A1A0 PC1.0 0x0072A3F0 XB1.0 ?.
NiPlane::NiPlane(const NiPoint3& kNormal, const NiPoint3& kPoint)
{
    m_kNormal = kNormal;
    m_fConstant = kNormal * kPoint;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 F0x00632310 XB1.2.1 ? PC1.2 F0x00909400 PC1.1 F0x007E25E0 PC1.0 F0x0061B720 XB1.0 ?.
bool NiPlane::operator!=(const NiPlane& plane)
{
    return !(*this == plane);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x00716EA0 XB1.2.1 ? PC1.2 F0x008E2810 PC1.1 F0x006BBC60 PC1.0 F0x0072A490 XB1.0 ?.
void NiPlane::LoadBinary(NiStream& stream)
{
    m_kNormal.LoadBinary(stream);
    NiStreamLoadBinary(stream, m_fConstant);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x00716EE0 XB1.2.1 ? PC1.2 F0x008F5A20 PC1.1 F0x0072A240 PC1.0 F0x0072A4D0 XB1.0 ?.
void NiPlane::SaveBinary(NiStream& stream)
{
    m_kNormal.SaveBinary(stream);
    NiStreamSaveBinary(stream, m_fConstant);
}

// Name src: Gamebryo 1.2.2.6. Args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x00716E40 XB1.2.1 0x8260C290 PC1.2 0x008E27B0 PC1.1 0x0072A1E0 PC1.0 0x0072A430 XB1.0 ?.
char* NiPlane::GetViewerString(const char* pPrefix) const
{
    unsigned int uiLen = strlen(pPrefix) + 56;
    char* pString = NiAlloc(char, uiLen);

    NiSprintf(pString, uiLen, "(%g,%g,%g), %g", m_kNormal.x, m_kNormal.y,
        m_kNormal.z, m_fConstant);

    return pString;
}

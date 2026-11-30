// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiMain/NiQuaternion.inl).
#include "Gamebryo2.0/CORELIBS/NiMain/NiMatrix3.h"
// Inline functions of NiQuaternion.h; included at its end, like Gamebryo's NiQuaternion.inl.

// Gamebryo deliberately leaves the components uninitialized.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline NiQuaternion::NiQuaternion()
{
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x006D5A40 XB1.2.1 ? PC1.2 0x00907E30 PC1.1 0x00775C50 PC1.0 0x00775ED0 XB1.0 ?.
inline bool NiQuaternion::operator!=(const NiQuaternion& other) const
{
    return m_fW != other.m_fW || m_fX != other.m_fX || m_fY != other.m_fY || m_fZ != other.m_fZ;
}

// Name src: Gamebryo 1.2.2.6. Args src: FNV PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiQuaternion::FromAngleAxisX(float fAngle)
{
    float fSin, fCos;
    NiSinCos(fAngle * 0.5f, fSin, fCos);
    m_fW = fCos;
    m_fX = fSin;
    m_fY = 0.0f;
    m_fZ = 0.0f;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline float NiQuaternion::Lerp(float v0, float v1, float percent)
{
    return v0 + percent * (v1 - v0);
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline float NiQuaternion::GetW() const
{
    return m_fW;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline float NiQuaternion::GetX() const
{
    return m_fX;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline float NiQuaternion::GetY() const
{
    return m_fY;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline float NiQuaternion::GetZ() const
{
    return m_fZ;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiQuaternion::SetW(float value)
{
    m_fW = value;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiQuaternion::SetX(float value)
{
    m_fX = value;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiQuaternion::SetY(float value)
{
    m_fY = value;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiQuaternion::SetZ(float value)
{
    m_fZ = value;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiQuaternion::GetValues(float& rw, float& rx, float& ry, float& rz) const
{
    rw = m_fW; rx = m_fX; ry = m_fY; rz = m_fZ;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiQuaternion::SetValues(float nw, float nx, float ny, float nz)
{
    m_fW = nw; m_fX = nx; m_fY = ny; m_fZ = nz;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline float NiQuaternion::Dot(const NiQuaternion& p, const NiQuaternion& q)
{
    return p.m_fW * q.m_fW + p.m_fX * q.m_fX + p.m_fY * q.m_fY + p.m_fZ * q.m_fZ;
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0047C600 XB1.2.1 0x821A82E8 PC1.2 0x0047C440 PC1.1 0x004753F0 PC1.0 0x00475480 XB1.0 ?.
inline void NiQuaternion::ToRotation(NiMatrix3& rot) const
{
    // operations (*,+,-) = 24

    float tx  = 2.0f*m_fX;
    float ty  = 2.0f*m_fY;
    float tz  = 2.0f*m_fZ;
    float twx = tx*m_fW;
    float twy = ty*m_fW;
    float twz = tz*m_fW;
    float txx = tx*m_fX;
    float txy = ty*m_fX;
    float txz = tz*m_fX;
    float tyy = ty*m_fY;
    float tyz = tz*m_fY;
    float tzz = tz*m_fZ;

    rot.SetCol(0, 1.0f-(tyy+tzz), txy+twz, txz-twy);
    rot.SetCol(1, txy-twz, 1.0f-(txx+tzz), tyz+twx);
    rot.SetCol(2, txz+twy, tyz-twx, 1.0f-(txx+tyy));
}


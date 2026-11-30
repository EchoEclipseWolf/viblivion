// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiMain/NiPixelFormat.inl).
// Inline functions of NiPixelFormat.h; included at the end of it, like Gamebryo's NiPixelFormat.inl.

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline unsigned int NiPixelFormat::GetLeastSignificant1Bit(unsigned int uiArg)
{
    if(!uiArg)
        return 0;

    unsigned int uiShift = 0;
    while(!(uiArg & 0x1))
    {
        uiShift++;
        uiArg >>= 1;
    }

    return uiShift;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline unsigned int NiPixelFormat::GetLeastSignificant0Bit(unsigned int uiArg)
{
    unsigned int uiShift = 0;
    while(uiArg & 0x1)
    {
        uiShift++;
        uiArg >>= 1;
    }

    return uiShift;
}

// Name & args src: Gamebryo 1.2.2.6. Locals src: OR PDB.
// FUNCTION PC1.2.1 0x00700B60 XB1.2.1 ? PC1.2 0x008A4E30 PC1.1 0x006D0AD0 PC1.0 0x006D0AA0 XB1.0 ?.
inline UInt32 NiPixelFormat::GetMask(Component eComp) const
{
    UInt32 uiShift = 0;
    for (UInt32 ui = 0; ui < 4; ++ui)
    {
        if (m_akComponents[ui].m_eComponent == eComp)
        {
            UInt32 uiMask = 0;
            UInt8 ucBPC = m_akComponents[ui].m_ucBitsPerComponent - 1;
            if (m_akComponents[ui].m_ucBitsPerComponent == 0)
                return 0;
            while (ucBPC != 0)
            {
                uiMask += 1 << ucBPC;
                --ucBPC;
            }
            uiMask += 1;
            uiMask <<= uiShift;
            if (!GetLittleEndian())
            {
                NiEndian::Swap32(reinterpret_cast<char*>(&uiMask), 1);
                uiMask >>= 32 - m_ucBitsPerPixel;
            }
            return uiMask;
        }
        uiShift += m_akComponents[ui].m_ucBitsPerComponent;
    }
    return 0;
}

// Name & args src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x00700C00 XB1.2.1 ? PC1.2 0x008CC460 PC1.1 0x006F2500 PC1.0 0x006F26E0 XB1.0 ?.
inline UInt8 NiPixelFormat::GetShift(Component eComp) const
{
    UInt8 shift = 0;
    for (UInt32 i = 0; i < 4; ++i)
    {
        if (m_akComponents[i].m_eComponent == eComp)
        {
            if (GetLittleEndian())
                return shift;
            shift += m_akComponents[i].m_ucBitsPerComponent;
            return m_ucBitsPerPixel - shift;
        }
        shift += m_akComponents[i].m_ucBitsPerComponent;
    }
    return 0;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline UInt8 NiPixelFormat::GetBitsPerPixel() const
{
    return m_ucBitsPerPixel;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline NiPixelFormat::Format NiPixelFormat::GetFormat() const
{
    return m_eFormat;
}

// Name src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline UInt32 NiPixelFormat::GetRendererHint() const
{
    return m_uiRendererHint;
}

// Name src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline UInt32 NiPixelFormat::GetExtraData() const
{
    return m_uiExtraData;
}

// Name src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiPixelFormat::SetRendererHint(UInt32 uiHint)
{
    m_uiRendererHint = uiHint;
}

// Name src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiPixelFormat::SetExtraData(UInt32 uiData)
{
    m_uiExtraData = uiData;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x0070E240 XB1.2.1 ? PC1.2 0x008995A0 PC1.1 0x006C5100 PC1.0 0x006C4FE0 XB1.0 ?.
inline bool NiPixelFormat::GetCompressed() const
{
    return m_eFormat >= FORMAT_DXT1 && m_eFormat <= FORMAT_DXT5;
}

// Name src: Gamebryo 1.2.2.6. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x0071B480 XB1.2.1 ? PC1.2 0x008A4E10 PC1.1 0x006D0AB0 PC1.0 0x006D0A80 XB1.0 ?.
inline bool NiPixelFormat::GetPalettized() const
{
    return m_eFormat == FORMAT_PAL || m_eFormat == FORMAT_PALALPHA;
}

// Name & args src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 0x0071B4A0 XB1.2.1 ? PC1.2 0x008A4ED0 PC1.1 0x006D0B70 PC1.0 0x006D0B40 XB1.0 ?.
inline UInt8 NiPixelFormat::GetBits(Component eComp) const
{
    for (UInt32 i = 0; i < NUM_COMPS; ++i)
        if (m_akComponents[i].m_eComponent == eComp)
            return m_akComponents[i].m_ucBitsPerComponent;
    return 0;
}

// Name src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiPixelFormat::SetLittleEndian(bool little)
{
    SetBit(little, 1);
}

// Name src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline bool NiPixelFormat::GetLittleEndian() const
{
    return GetBit(1);
}

// Name src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiPixelFormat::SetComponent(UInt32 uiWhichComponent, Component eComponent, Representation eRep, UInt8 ucBPC, bool bSigned)
{
    m_akComponents[uiWhichComponent].m_bSigned = bSigned;
    m_akComponents[uiWhichComponent].m_ucBitsPerComponent = ucBPC;
    m_akComponents[uiWhichComponent].m_eRepresentation = eRep;
    m_akComponents[uiWhichComponent].m_eComponent = eComponent;
}

// Name src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiPixelFormat::SetBitsPerPixel(UInt8 ucBits)
{
    m_ucBitsPerPixel = ucBits;
}

// Name src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiPixelFormat::SetFormat(Format eFormat)
{
    m_eFormat = eFormat;
}

// Name src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiPixelFormat::SetTiling(Tiling eTiling)
{
    m_eTiling = eTiling;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x0071AD40 XB1.2.1 0x8260F3A0 PC1.2 0x008E6730 PC1.1 0x00738A50 PC1.0 0x00738C00 XB1.0 ?.
inline bool NiPixelFormat::operator==(const NiPixelFormat& rhs) const
{
    if (rhs.m_eFormat != m_eFormat || rhs.m_uFlags != m_uFlags ||
        rhs.m_eTiling != m_eTiling ||
        rhs.m_ucBitsPerPixel != m_ucBitsPerPixel)
        return false;

    if (rhs.m_uiRendererHint != m_uiRendererHint &&
        m_uiRendererHint != INVALID_RENDERER_HINT &&
        rhs.m_uiRendererHint != INVALID_RENDERER_HINT)
        return false;

    for (int i = 0; i < NUM_COMPS; ++i)
    {
        if (rhs.m_akComponents[i].m_eComponent !=
            m_akComponents[i].m_eComponent ||
            rhs.m_akComponents[i].m_eRepresentation !=
            m_akComponents[i].m_eRepresentation ||
            rhs.m_akComponents[i].m_ucBitsPerComponent !=
            m_akComponents[i].m_ucBitsPerComponent ||
            rhs.m_akComponents[i].m_bSigned !=
            m_akComponents[i].m_bSigned)
            return false;
    }
    return true;
}

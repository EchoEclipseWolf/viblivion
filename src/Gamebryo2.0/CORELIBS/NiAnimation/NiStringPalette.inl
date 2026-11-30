// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiAnimation/NiStringPalette.inl).
// Inline functions of NiStringPalette.h; included at the end of it, like Gamebryo's NiStringPalette.inl.

// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 0x00711980 PC1.0 0x00711B80 XB1.0 ?.
inline NiStringPalette::~NiStringPalette()
{
    delete[] m_pcBuffer;
}

// Name src: Gamebryo 1.2.2.6. Locals src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 0x006C5EA0 XB1.2.1 ? PC1.2 0x00960C40 PC1.1 0x00711610 PC1.0 0x00711860 XB1.0 ?.
inline void NiStringPalette::ReallocateBuffer()
{
    unsigned int uiNewAllocatedSize = m_uiAllocatedSize * 2;
    char* pcNewBuffer = NiAlloc(char, uiNewAllocatedSize);
    unsigned int uiDestSize = uiNewAllocatedSize * sizeof(char);
    memset(pcNewBuffer, 0, uiDestSize);

#if OBLIVION_VERSION < OBLIVION_1_2_0214
    NiMemcpy(pcNewBuffer, uiDestSize, m_pcBuffer, m_uiAllocatedSize * sizeof(char));
#else
    memcpy(pcNewBuffer, m_pcBuffer, m_uiAllocatedSize * sizeof(char));
#endif
    delete[] m_pcBuffer;
    m_pcBuffer = pcNewBuffer;
    m_uiAllocatedSize = uiNewAllocatedSize;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline char* NiStringPalette::GetBasePointer() const
{
    return m_pcBuffer;
}

// Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x006C5D80 XB1.2.1 0x826675E8 PC1.2 0x00960B20 PC1.1 0x00711500 PC1.0 0x00711750 XB1.0 ?.
inline NiStringPalette::NiStringPalette(UInt32 uiAllocatedSize) :
    m_pcBuffer(NULL), m_uiAllocatedSize(uiAllocatedSize), m_uiEndOfBuffer(0)
{
    if (m_uiAllocatedSize > 0)
    {
        m_pcBuffer = NiAlloc(char, m_uiAllocatedSize);
        memset(m_pcBuffer, 0, m_uiAllocatedSize * sizeof(char));
    }
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (uiStringLocation -> const unsigned int uiNewOffset; uiStringLocation -> uiNewOffset; uiStringLocation -> uiNewOffset).
// FUNCTION PC1.2.1 0x006C6270 XB1.2.1 0x82668620 PC1.2 0x00960FC0 PC1.1 0x007119A0 PC1.0 0x00711BA0 XB1.0 ?.
inline UInt32 NiStringPalette::AddString(const char* pcString)
{
    assert(pcString != NULL);

    unsigned int uiStringLocation;
    if (FindString(pcString, uiStringLocation))
    {
        return uiStringLocation;
    }

    unsigned int uiStringLength = strlen(pcString) + 1;
    if (m_uiEndOfBuffer + uiStringLength > m_uiAllocatedSize)
    {
        ReallocateBuffer();
        assert(m_uiEndOfBuffer + uiStringLength <= m_uiAllocatedSize);
    }

    const unsigned int uiNewOffset = m_uiEndOfBuffer;
    char* pcStringLocation = m_pcBuffer + uiNewOffset;
    *pcStringLocation = '\0';
    strcpy(pcStringLocation, pcString);
    m_uiEndOfBuffer += uiStringLength;

    return uiNewOffset;
}

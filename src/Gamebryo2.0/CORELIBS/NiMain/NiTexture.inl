// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiMain/NiTexture.inl).
// Inline functions of NiTexture.h; included at the end of it, like Gamebryo's NiTexture.inl.

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline bool NiTexture::GetMipmapByDefault()
{
    return ms_bMipmapByDefault;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiTexture::SetMipmapByDefault(bool bMipmap)
{
    ms_bMipmapByDefault = bMipmap;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline NiTexture* NiTexture::GetListNext()
{
    return m_pkNext;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline NiTexture* NiTexture::GetListPrev()
{
    return m_pkPrev;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline const NiTexture::FormatPrefs& NiTexture::GetFormatPreferences() const
{
    return m_kFormatPrefs;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiTexture::SetRendererData(RendererData* data)
{
    m_pkRendererData = data;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline NiTexture::RendererData* NiTexture::GetRendererData() const
{
    return m_pkRendererData;
}

// Name src: Gamebryo 1.2.2.6
// FUNCTION PC1.2.1 0x0054F7D0 XB1.2.1 ? PC1.2 0x0054FA60 PC1.1 0x00542B70 PC1.0 0x00543240 XB1.0 ?.
inline const NiPixelFormat* NiTexture::GetPixelFormat() const
{
    if (m_pkRendererData)
        return m_pkRendererData->GetPixelFormat();
    return 0;
}

// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline NiTexture::NiTexture()
    : m_pkRendererData(0)
{
    AddTextureToList();
}

// Name src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline UInt32 NiDynamicTexture::GetWidth() const
{
    return m_uiWidth;
}

// Name src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline UInt32 NiDynamicTexture::GetHeight() const
{
    return m_uiHeight;
}

// Name src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline bool NiDynamicTexture::GetTiled() const
{
    return m_bTiled != 0;
}

// Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0072A8B0 XB1.2.1 0x82620F50 PC1.2 0x008F6270 PC1.1 0x0074BC80 PC1.0 0x0074BD20 XB1.0 ?.
inline NiRenderedTexture::NiRenderedTexture()
{
}

// Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00701C60 XB1.2.1 0x825D6218 PC1.2 0x008BA330 PC1.1 0x006DE4A0 PC1.0 0x006DE4E0 XB1.0 ?.
#if OBLIVION_VERSION >= OBLIVION_1_2_0214
inline NiTexture::~NiTexture()
#else
// 1.0/1.1: no EH frame, base dtor tail-jumped.
// Name src: Gamebryo 1.2.2.6. Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 F0x006DE4A0 PC1.0 F0x006DE4E0 XB1.0 ?.
inline __declspec(nothrow) NiTexture::~NiTexture()
#endif
{
    delete m_pkRendererData;
    RemoveTextureFromList();
}

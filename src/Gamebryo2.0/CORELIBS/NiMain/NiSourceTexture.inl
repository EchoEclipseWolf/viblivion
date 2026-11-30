// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiMain/NiSourceTexture.inl).
// Inline functions of NiSourceTexture.h; included at the end of it, like Gamebryo's NiSourceTexture.inl.

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline const char* NiSourceTexture::GetPlatformSpecificFilename() const
{
    return m_pcPlatformFilename;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline const NiPixelFormat* NiSourceTexture::GetRendererPixelFormat() const
{
    if (m_pkRendererData)
        return m_pkRendererData->GetPixelFormat();
    else
        return 0;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiSourceTexture::SetUsePreloading(bool bPreload)
{
    ms_bPreload = bPreload;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline bool NiSourceTexture::GetUsePreloading()
{
    return ms_bPreload;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiSourceTexture::SetDestroyAppDataFlag(bool bDestroy)
{
    ms_bDestroyAppData = bDestroy;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline bool NiSourceTexture::GetDestroyAppDataFlag()
{
    return ms_bDestroyAppData;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline const char* NiSourceTexture::GetFilename() const
{
    return m_pcFilename;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline bool NiSourceTexture::GetLoadDirectToRendererHint() const
{
    return m_bLoadDirectToRendererHint;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline bool NiSourceTexture::GetStatic() const
{
    return m_bStatic;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiSourceTexture::SetLoadDirectToRendererHint(bool v)
{
    m_bLoadDirectToRendererHint = v;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiSourceTexture::SetStatic(bool v)
{
    m_bStatic = v;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline NiPixelData* NiSourceTexture::GetSourcePixelData()
{
    return m_spSrcPixelData;
}

// FUNCTION PC1.2.1 0x00701CD0 XB1.2.1 0x825EF048 PC1.2 0x008CD3B0 PC1.1 0x006F34A0 PC1.0 0x006F3680 XB1.0 ?.
inline NiSourceTexture::NiSourceTexture()
    : NiTexture(), cLooked(0), m_pcFilename(0), m_pcPlatformFilename(0),
      m_spSrcPixelData(0), m_bStatic(1), m_bLoadDirectToRendererHint(1),
      m_pkPersistentSrcRendererData(0)
{
    /* */
}

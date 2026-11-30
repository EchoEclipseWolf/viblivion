// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiAnimation/NiUVController.inl).
// Inline functions of NiUVController.h; included at the end of it, like Gamebryo's NiUVController.inl.

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline unsigned int NiUVController::GetNumUOffsetKeys() const
{
    return m_spUVData ? m_spUVData->GetNumUOffsetKeys() : 0;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline unsigned int NiUVController::GetNumVOffsetKeys() const
{
    return m_spUVData ? m_spUVData->GetNumVOffsetKeys() : 0;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline unsigned int NiUVController::GetNumUTilingKeys() const
{
    return m_spUVData ? m_spUVData->GetNumUTilingKeys() : 0;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline unsigned int NiUVController::GetNumVTilingKeys() const
{
    return m_spUVData ? m_spUVData->GetNumVTilingKeys() : 0;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiUVController::SetUVData(NiUVData* pData)
{
    m_spUVData = pData;
    m_uiLastUOffsetIdx = 0;
    m_uiLastVOffsetIdx = 0;
    m_uiLastUTilingIdx = 0;
    m_uiLastVTilingIdx = 0;

    ResetKeyTimeExtrema();
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline NiUVData* NiUVController::GetUVData()
{
    return m_spUVData;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline unsigned short NiUVController::GetTextureSet() const
{
    return m_usTextureSet;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiUVController::SetTextureSet(unsigned short usTextureSet)
{
    m_usTextureSet = usTextureSet;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006D5200 XB1.2.1 0x8267C840 PC1.2 0x00971960 PC1.1 0x00775490 PC1.0 0x00775710 XB1.0 ?.
inline void NiUVController::SetTarget(NiObjectNET* pkTarget)
{
    m_spUVData->SetLastUVOffsetTiling(0.0f, 0.0f, 1.0f, 1.0f);

    NiTimeController::SetTarget(pkTarget);
}

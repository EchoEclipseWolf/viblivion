// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiAnimation/NiTextureTransformController.inl).
// Inline functions of NiTextureTransformController.h; included at the end of it, like Gamebryo's NiTextureTransformController.inl.

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiTextureTransformController::SetAffectedMember(TransformMember eMember)
{
    m_eMember = eMember;
    ResetCtlrID();
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline NiTexturingProperty::Map* NiTextureTransformController::GetMap()
{
    return m_pkMap;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x006D6C80 XB1.2.1 0x8267E400 PC1.2 0x00973320 PC1.1 0x00776D70 PC1.0 0x00777000 XB1.0 ?.
inline bool NiTextureTransformController::SetInternalMap()
{
    // Check if we are already set
    if (m_pkMap)
        return true;
    NiTexturingProperty* pkProp = static_cast<NiTexturingProperty*>(m_pTarget);
    if (!pkProp)
        return false;

    if (m_bShaderMap)
    {
        m_pkMap = ((NiTexturingProperty*)m_pTarget)->GetShaderMap(
            m_uiMapIndex);
    }
    else
        m_pkMap = pkProp->GetMaps().GetAt(m_uiMapIndex);
    if (m_pkMap)
        return true;
    return false;
}

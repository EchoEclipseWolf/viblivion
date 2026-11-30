// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiMain/NiDefaultAVObjectPalette.inl).
// Inline functions of NiDefaultAVObjectPalette.h; included at its end, like Gamebryo's NiDefaultAVObjectPalette.inl.

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x004D9B40 XB1.2.1 ? PC1.2 F0x004D9B40 PC1.1 F0x00771F00 PC1.0 F0x007FF0E0 XB1.0 ?.
inline NiAVObject* NiDefaultAVObjectPalette::GetScene()
{
    return m_pkScene;
}

// Name & args src: Gamebryo 1.2.2.6. Locals src: OR PDB.
// FUNCTION PC1.2.1 0x006C5430 XB1.2.1 0x8260A7F0 PC1.2 0x008E2250 PC1.1 0x007042E0 PC1.0 0x00704530 XB1.0 ?.
inline NiAVObject* NiDefaultAVObjectPalette::GetAVObject(const char* pcName)
{
    NiAVObject* pkObj = 0;
    return m_kHash.GetAt(pcName, pkObj) ? pkObj : 0;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006C5460 XB1.2.1 0x8260A838 PC1.2 0x008E2280 PC1.1 0x00704310 PC1.0 0x00704560 XB1.0 ?.
inline void NiDefaultAVObjectPalette::SetAVObject(const char* pcName, NiAVObject* pkObj)
{
    if (pkObj == NULL)
        m_kHash.RemoveAt(pcName);
    else
        m_kHash.SetAt(pcName, pkObj);
}


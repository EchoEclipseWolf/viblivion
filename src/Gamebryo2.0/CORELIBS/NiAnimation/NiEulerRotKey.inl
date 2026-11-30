// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiAnimation/NiEulerRotKey.inl).
// Inline functions of NiEulerRotKey.h; included at the end of it, like Gamebryo's NiEulerRotKey.inl.

// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline NiEulerRotKey::~NiEulerRotKey()
{
}

// Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006BE430 XB1.2.1 ? PC1.2 0x009597D0 PC1.1 0x006EBAD0 PC1.0 0x006EBCA0 XB1.0 ?.
inline NiEulerRotKey::NiEulerRotKey()
{
    m_uiNumKeys[0] = 0;
    m_uiNumKeys[1] = 0;
    m_uiNumKeys[2] = 0;
    m_apkKeys[0] = 0;
    m_apkKeys[1] = 0;
    m_apkKeys[2] = 0;
    m_eType[0] = NiAnimationKey::NOINTERP;
    m_eType[1] = NiAnimationKey::NOINTERP;
    m_eType[2] = NiAnimationKey::NOINTERP;
    m_uiLastIdx[0] = 0;
    m_uiLastIdx[1] = 0;
    m_uiLastIdx[2] = 0;
    m_ucSizes[0] = 0;
    m_ucSizes[1] = 0;
    m_ucSizes[2] = 0;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x006D3100 XB1.2.1 0x82679228 PC1.2 0x0096DF90 PC1.1 0x00773060 PC1.0 0x00773300 XB1.0 ?.
inline void NiEulerRotKey::Initialize(NiFloatKey* pkX, UInt32 xCount, NiAnimationKey::KeyType xType,
    NiFloatKey* pkY, UInt32 yCount, NiAnimationKey::KeyType yType,
    NiFloatKey* pkZ, UInt32 zCount, NiAnimationKey::KeyType zType)
{
    CleanUp();
    m_uiNumKeys[0] = xCount;
    m_apkKeys[0] = pkX;
    m_eType[0] = xType;
    m_uiNumKeys[1] = yCount;
    m_apkKeys[1] = pkY;
    m_eType[1] = yType;
    m_uiNumKeys[2] = zCount;
    m_apkKeys[2] = pkZ;
    m_eType[2] = zType;
    m_uiLastIdx[0] = 0;
    m_uiLastIdx[1] = 0;
    m_uiLastIdx[2] = 0;
    
    for (int i = 0; i < 3; i++)
    {
        if (m_uiNumKeys[i])
            m_ucSizes[i] = NiAnimationKey::GetKeySize(NiAnimationKey::FLOATKEY, m_eType[i]);
        else
            m_ucSizes[i] = 0;
    }
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline NiFloatKey* NiEulerRotKey::GetKeys(UInt8 index) const
{
    return m_apkKeys[index];
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline UInt32 NiEulerRotKey::GetNumKeys(UInt8 index) const
{
    return m_uiNumKeys[index];
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline NiAnimationKey::KeyType NiEulerRotKey::GetType(UInt8 index) const
{
    return m_eType[index];
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline UInt8 NiEulerRotKey::GetKeySize(UInt8 index) const
{
    return m_ucSizes[index];
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiEulerRotKey::SetKeys(UInt8 index, NiFloatKey* keys)
{
    m_apkKeys[index] = keys; m_uiLastIdx[index] = 0;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiEulerRotKey::SetNumKeys(UInt8 index, UInt32 count)
{
    m_uiNumKeys[index] = count; m_uiLastIdx[index] = 0;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiEulerRotKey::SetType(UInt8 index, NiAnimationKey::KeyType type)
{
    m_eType[index] = type;
    m_uiLastIdx[index] = 0;
    m_ucSizes[index] = NiAnimationKey::GetKeySize(NiAnimationKey::FLOATKEY, type);
}

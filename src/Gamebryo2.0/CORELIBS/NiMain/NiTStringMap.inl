// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiMain/NiTStringMap.inl).
// Inline functions of NiTStringMap.h; included at its end, like Gamebryo's NiTStringMap.inl.

// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
template <class Parent, class Value> inline
NiTStringTemplateMap<Parent, Value>::NiTStringTemplateMap(UInt32 hashSize)
    : Parent(hashSize)
{
    m_bCopy = true;
}

// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
template <class Parent, class Value> inline
NiTStringTemplateMap<Parent, Value>::NiTStringTemplateMap(UInt32 hashSize, bool copy)
    : Parent(hashSize), m_bCopy(copy)
{
}

// FUNCTION PC1.2.1 0x006C4F30 XB1.2.1 ? PC1.2 0x008E1F40 PC1.1 0x007031F0 PC1.0 0x00703450 XB1.0 ?.
template <class Parent, class Value> inline
NiTStringTemplateMap<Parent, Value>::~NiTStringTemplateMap()
{
    if (m_bCopy)
    {
        for (UInt32 i = 0; i < this->m_uiHashSize; i++)
        {
            NiTMapItem<const char*, Value>* pkItem = this->m_ppkHashTable[i];
            while (pkItem)
            {
                NiTMapItem<const char*, Value>* save = pkItem;
                pkItem = pkItem->m_pkNext;
                delete[] (char*)save->m_key;
            }
        }
    }
}

// Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
template <class Parent, class Value> inline
void NiTStringTemplateMap<Parent, Value>::SetAt(const char* pcKey, Value val)
{
    Parent::SetAt(pcKey, val);
}

// Name & args src: Gamebryo 1.2.2.6. Locals src: OR PDB.
// FUNCTION PC1.2.1 0x007DAED0 XB1.2.1 0x82603C58 PC1.2 0x004A20F0 PC1.1 0x0072FC00 PC1.0 0x006E3FE0 XB1.0 ?.
template <class Parent, class Value> inline
UInt32 NiTStringTemplateMap<Parent, Value>::KeyToHashIndex(const char* pKey) const
{
    UInt32 uiHash = 0;
    while (*pKey)
        uiHash = (uiHash << 5) + uiHash + *pKey++;
    return uiHash % this->m_uiHashSize;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (strcmp -> _stricmp).
// FUNCTION PC1.2.1 0x00584D10 XB1.2.1 0x825E4E88 PC1.2 0x0046C310 PC1.1 0x00544C50 PC1.0 0x00516750 XB1.0 ?.
template <class Parent, class Value> inline
bool NiTStringTemplateMap<Parent, Value>::IsKeysEqual(const char* pcKey1, const char* pcKey2) const
{
    return _stricmp(pcKey1, pcKey2) == 0;
}

// Name & args src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x006C4F80 XB1.2.1 0x822E31F8 PC1.2 0x0090F320 PC1.1 0x006E3DF0 PC1.0 0x00434400 XB1.0 ?.
template <class Parent, class Value> inline
void NiTStringTemplateMap<Parent, Value>::SetValue(NiTMapItem<const char*, Value>* pkItem, const char* pcKey, Value val)
{
    if (m_bCopy)
    {
        size_t size = strlen(pcKey) + 1;
        char* copy = static_cast<char*>(operator new(size));
        pkItem->m_key = copy;
        NiStrcpy(copy, size, pcKey);
    }
    else
        pkItem->m_key = pcKey;
    pkItem->m_val = val;
}

// Name & args src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x00584D30 XB1.2.1 0x822AB1E0 PC1.2 0x008BC4E0 PC1.1 0x00780F60 PC1.0 0x0070DF70 XB1.0 ?.
template <class Parent, class Value> inline
void NiTStringTemplateMap<Parent, Value>::ClearValue(NiTMapItem<const char*, Value>* pkItem)
{
    if (m_bCopy)
        delete[] pkItem->m_key;
}

// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
template <class Value> inline
NiTStringPointerMap<Value>::NiTStringPointerMap(UInt32 hashSize, bool copy)
    : NiTStringTemplateMap<NiTPointerMap<const char*, Value>, Value>( hashSize, copy)
{
}

// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
template <class Value> inline
NiTStringMap<Value>::NiTStringMap(UInt32 hashSize, bool copy)
    : NiTStringTemplateMap<NiTMap<const char*, Value>, Value>( hashSize, copy)
{
}

// File src: OR PDB (W:/Altar/Oblivion/Sources/Havok/sdk/include/common/hkbase/string/hkString.inl).

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
HK_FORCE_INLINE const char* hkString::cString() const { return m_string; }

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
HK_FORCE_INLINE hkString::hkString(const hkString& other)
{ Rep* r = reinterpret_cast<Rep*>(other.m_string - 12); ++r->m_references; m_string = reinterpret_cast<char*>(r) + 12; }

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
HK_FORCE_INLINE hkString::hkString()
{ ++getEmptyStringRep().m_references; m_string = getEmptyStringRep().getData(); }

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
HK_FORCE_INLINE hkString::hkString(const char* s)
{
    if (s)
    {
        int len = strLen(s);
        m_string = reinterpret_cast<char*>(Rep::create(len)) + 12;
        memCpy(m_string, s, len + 1);
    }
    else
    {
        ++getEmptyStringRep().m_references;
        m_string = getEmptyStringRep().getData();
    }
}

// Name src: TDU PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
HK_FORCE_INLINE void HK_CALL hkString::memCpy16(void* dst, const void* src, int numQuads)
{
    const hkUint32* src32 = reinterpret_cast<const hkUint32*>(src);
    hkUint32* dst32 = reinterpret_cast<hkUint32*>(dst);
    for (int i = numQuads - 1; i >= 0; i--)
    {
        dst32[0] = src32[0];
        dst32[1] = src32[1];
        dst32[2] = src32[2];
        dst32[3] = src32[3];
        dst32 += 4;
        src32 += 4;
    }
}

// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
HK_FORCE_INLINE hkString& hkString::operator=(char* text)
{
    const int length = hkString::strLen(text);
    if (getRep().m_capacity < length || getRep().m_references > 0)
    {
        Rep* data = &getRep();
        if (--data->m_references < 0)
        {
            data->freeMemory();
        }
        m_string = Rep::create(length)->getData();
    }
    hkString::memCpy(m_string, text, length + 1);
    getRep().m_length = length;
    return *this;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
HK_FORCE_INLINE hkString& hkString::operator=(const char* s)
{
    if (s && *s)
    {
        int len = strLen(s);
        if (getRep().m_capacity < len || getRep().m_references > 0)
        {
            Rep* r = &getRep();
            if (--r->m_references < 0) r->freeMemory();
            m_string = reinterpret_cast<char*>(Rep::create(len)) + 12;
        }
        memCpy(m_string, s, len + 1);
        getRep().m_length = len;
    }
    else
    {
        Rep* r = &getRep();
        if (--r->m_references < 0) r->freeMemory();
        ++getEmptyStringRep().m_references;
        m_string = getEmptyStringRep().getData();
    }
    return *this;
}

// Name src: TDU PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
HK_FORCE_INLINE int hkString::compareTo(const char* other) const
{
	return strCmp(cString(), other);
}

// Name src: Havok 5.1.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
HK_FORCE_INLINE hkBool hkString::operator==(const char* other) const
{
	return compareTo(other) == 0;
}

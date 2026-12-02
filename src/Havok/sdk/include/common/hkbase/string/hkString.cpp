// File src: TDU PDB (d:/eden-prog/games/testdrive/dev/libs/xenon/middleware/havok3.1.1/include/common/hkbase/string/hkstring.h).

#include <hkbase/string/hkString.h>

#include <stdarg.h>
#include <stdio.h>
#include <string.h>

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x008B1720 XB1.2.1 ? PC1.2 0x00709B60 PC1.1 0x00758F10 PC1.0 0x00758F60 XB1.0 ?.
int HK_CALL hkString::vsnprintf(char* buf, int len, const char* fmt, void* hkargs)
{
#ifdef _WIN32
    return _vsnprintf(buf, len, fmt, static_cast<char*>(hkargs));
#else
    return ::vsnprintf(buf, len, fmt, *static_cast<va_list*>(hkargs));   // hkargs points at a va_list
#endif
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008B1730 XB1.2.1 0x827BDAE0 PC1.2 0x00709B70 PC1.1 0x00758F20 PC1.0 0x00758F70 XB1.0 ?.
int HK_CALL hkString::snprintf(char* destination, int count, const char* format, ...)
{
#ifdef _WIN32
    return _vsnprintf(destination, count, format,
        reinterpret_cast<char*>(&format) + sizeof(format));
#else
    va_list args;
    va_start(args, format);
    int r = ::vsnprintf(destination, count, format, args);
    va_end(args);
    return r;
#endif
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008B1750 XB1.2.1 ? PC1.2 0x00709B90 PC1.1 0x00758F40 PC1.0 0x00758F90 XB1.0 ?.
int HK_CALL hkString::sprintf(char* destination, const char* format, ...)
{
#ifdef _WIN32
    return vsprintf(destination, format,
        reinterpret_cast<char*>(&format) + sizeof(format));
#else
    va_list args;
    va_start(args, format);
    int r = ::vsprintf(destination, format, args);
    va_end(args);
    return r;
#endif
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x008B1770 XB1.2.1 0x827BDB70 PC1.2 0x00709BB0 PC1.1 0x00758F60 PC1.0 0x00412720 XB1.0 ?.
int HK_CALL hkString::strCmp(const char* a, const char* b)
{
    return strcmp(a, b);
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline char HK_CALL hkString::toLower(char c)
{
    return (c >= 'A' && c <= 'Z') ? static_cast<char>(c + ('a' - 'A')) : c;
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x008B17C0 XB1.2.1 ? PC1.2 0x00709C00 PC1.1 0x00758FB0 PC1.0 0x00758FB0 XB1.0 ?.
int HK_CALL hkString::strCasecmp(const char* a, const char* b)
{
    int i = 0;
    while (a[i] != 0 || b[i] != 0)
    {
        if (toLower(a[i]) < toLower(b[i]))
            return -1;
        else if (toLower(a[i]) > toLower(b[i]))
            return 1;
        ++i;
    }
    return 0;
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x008B1840 XB1.2.1 ? PC1.2 0x00709C80 PC1.1 0x00759030 PC1.0 0x00759030 XB1.0 ?.
void HK_CALL hkString::strNcpy(char* dst, const char* src, int n)
{
    if (n)
        strncpy(dst, src, static_cast<unsigned int>(n));
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x008B1860 XB1.2.1 0x827BDC98 PC1.2 0x00709CA0 PC1.1 0x00759050 PC1.0 0x00759050 XB1.0 ?.
int HK_CALL hkString::strLen(const char* src)
{
    return static_cast<int>(strlen(src));
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x008B1880 XB1.2.1 ? PC1.2 0x00709CC0 PC1.1 0x00759070 PC1.0 0x00759070 XB1.0 ?.
const char* HK_CALL hkString::strRchr(const char* haystack, int needle)
{
    return strrchr(haystack, needle);
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x008B1890 XB1.2.1 0x827BDCC8 PC1.2 0x00709CD0 PC1.1 0x00759080 PC1.0 0x00759080 XB1.0 ?.
void HK_CALL hkString::memCpy(void* dst, const void* src, int n)
{
    memcpy(dst, src, static_cast<unsigned int>(n));
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x008B18B0 XB1.2.1 ? PC1.2 0x00709CF0 PC1.1 0x007590A0 PC1.0 0x007590A0 XB1.0 ?.
void HK_CALL hkString::memMove(void* dst, const void* src, int n)
{
    memmove(dst, src, n);
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x008B18C0 XB1.2.1 0x827BDCD8 PC1.2 0x00709D00 PC1.1 0x007590B0 PC1.0 0x007590B0 XB1.0 ?.
void HK_CALL hkString::memSet(void* dst, int c, int n)
{
    ::memset(dst, c, (unsigned int)n);
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x008B18F0 XB1.2.1 0x827BDCE0 PC1.2 0x00709D30 PC1.1 0x007590E0 PC1.0 0x007590E0 XB1.0 ?.
char* HK_CALL hkString::strDup(const char* src)
{
    const int length = strlen(src);
    char* result = static_cast<char*>(hkMemory::getInstance().allocate(length + 1, HK_MEMORY_CLASS_STRING));
    strcpy(result, src);
    return result;
}

/* the 5.1 spelling of Rep is hkStringData (allocate = create, deallocate = freeMemory) */
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008B1930 XB1.2.1 0x827BDD68 PC1.2 0x00709D70 PC1.1 0x00759120 PC1.0 0x00759120 XB1.0 ?.
void hkString::Rep::freeMemory()
{
    hkMemory::getInstance().deallocateChunk(this, getSize(), HK_MEMORY_CLASS_STRING);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008B1950 XB1.2.1 0x827BDD90 PC1.2 0x00709D90 PC1.1 0x00759140 PC1.0 0x00759140 XB1.0 ?.
hkString::Rep* hkString::Rep::create(int length)
{
    int capacity = length;
    if (capacity < 51)
        capacity = 51;
    Rep* rep = static_cast<Rep*>(hkMemory::getInstance().allocateChunk(capacity + sizeof(Rep) + 1, HK_MEMORY_CLASS_STRING));
    rep->m_length = length;
    rep->m_capacity = capacity;
    rep->m_references = 0;
    return rep;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008B1990 XB1.2.1 0x827BDE00 PC1.2 0x00709DD0 PC1.1 0x00759180 PC1.0 0x00759180 XB1.0 ?.
void HK_CALL hkString::printf(const char* fmt, ...)
{
    if (getRep().m_references > 0 || getRep().getSize() < 51)
    {
        getRep().unRef();
        m_string = Rep::create(255)->getData();
    }
    va_list args;
    va_start(args, fmt);
    while (true)
    {
        const int size = getRep().getSize();
#ifdef _WIN32
        const int count = hkString::vsnprintf(m_string, size / 2, fmt, args);
#else
        // A copy per try (vsnprintf consumes it), passed by address: aarch64's va_list is a struct, not an array.
        va_list copy;
        va_copy(copy, args);
        const int count = hkString::vsnprintf(m_string, size / 2, fmt, &copy);
        va_end(copy);
#endif
        if (count >= 0 && count < size)
        {
            getRep().m_length = count;
            break;
        }
        if (count < 0)
        {
            getRep().unRef();
            m_string = Rep::create(size * 2 > 255 ? size * 2 : 255)->getData();
        }
        else
        {
            getRep().unRef();
            m_string = Rep::create(count)->getData();
        }
    }
    va_end(args);
}

// GLOBAL PC1.2.1 0x00BA7FB8 XB1.2.1 ? PC1.2 0x00B9C9B8 PC1.1 0x00B634A8 PC1.0 0x00B49828 XB1.0 ?. Name src: TDU PDB
char hkString::s_emptyStringRep[sizeof(hkString::Rep) + 4];

// File src: OR PDB (W:/Altar/Oblivion/Sources/Havok/sdk/include/common/hkbase/string/hkString.h).
#ifndef HK_SDK_COMMON_HKBASE_STRING_HKSTRING_H
#define HK_SDK_COMMON_HKBASE_STRING_HKSTRING_H
#include <hkbase/hkBase.h>
#include <hkmath/hkMath.h>

// Type location src: FNV PDB.
// CLASS hkString. Name src: TDU PDB
class hkString
{
	friend class hkProcessFactory;
	friend class hkServerProcessHandler;
	friend class hkVisualDebugger;
public:
    // Type location src: inferred.
    enum ReplaceType 
    {
        REPLACE_ONE = 0, REPLACE_ALL = 1
    };
    // Type location src: inferred.
    struct Rep
    {
    public:
        // Name src: OR PDB.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        HK_FORCE_INLINE char* getData() { return reinterpret_cast<char*>(this + 1); }
        const char* getData() const;
        char* refCopy();
        // Name src: OR PDB.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        int getSize() const { return m_capacity + sizeof(Rep) + 1; }
        // Name src: OR PDB.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        HK_FORCE_INLINE void unRef() { if (--m_references < 0) freeMemory(); }
        // Name src: OR PDB.
        // FUNCTION PC1.2.1 0x008B1930 XB1.2.1 0x827BDD68 PC1.2 0x00709D70 PC1.1 0x00759120 PC1.0 0x00759120 XB1.0 ?.
        void freeMemory();
        hkString::Rep* clone() const;
        // Name src: OR PDB.
        // FUNCTION PC1.2.1 0x008B1950 XB1.2.1 0x827BDD90 PC1.2 0x00709D90 PC1.1 0x00759140 PC1.0 0x00759140 XB1.0 ?.
        static hkString::Rep* create(int);
        int m_length;  // +0x0. Name src: OR PDB
        int m_capacity;  // +0x4. Name src: OR PDB
        int m_references;  // +0x8. Name src: OR PDB
    };
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(HK_MEMORY_CLASS_STRING, hkString)
    private:
    hkString(hkString::Rep*);
    public:
    hkString(const char*, int);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE hkString(const hkString& other);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE hkString();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE hkString(const char* s);
    HK_FORCE_INLINE hkString& operator=(char* text);
    HK_FORCE_INLINE hkString& operator=(const char* s);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE ~hkString()
    {
        Rep* r = reinterpret_cast<Rep*>(m_string - 12);
        if (--r->m_references < 0)
        {
            r->freeMemory();
        }
    }
    char operator[](int) const;
    // unsupported signature (base(0,0)): printf base(1,0) (base(2,1)*,base(0,0)) cc=0
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008B1990 XB1.2.1 0x827BDE00 PC1.2 0x00709DD0 PC1.1 0x00759180 PC1.0 0x00759180 XB1.0 ?.
    void HK_CALL printf(const char* fmt, ...);  // Added. Name src: EXE.
    int indexOf(char, int, int) const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE const char* cString() const;
    // Name src: TDU PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE int compareTo(const char*) const;
    int compareTo(const hkString&) const;
    int compareToIgnoreCase(const char*) const;
    int compareToIgnoreCase(const hkString&) const;
    hkBool operator<(const hkString&) const;
    HK_FORCE_INLINE hkBool operator==(const char*) const;
    hkBool operator==(const hkString&) const;
    hkBool operator!=(const char*) const;
    hkBool operator!=(const hkString&) const;
    hkBool beginsWith(const char*) const;
    hkBool beginsWith(const hkString&) const;
    hkBool endsWith(const char*) const;
    hkBool endsWith(const hkString&) const;
    hkString operator+(const char*) const;
    hkString operator+(const hkString&) const;
    hkString& operator+=(const char*);
    hkString& operator+=(const hkString&);
    int getLength() const;
    hkString replace(const hkString&, const hkString&, hkString::ReplaceType) const;
    hkString replace(char, char, hkString::ReplaceType) const;
    hkString asUpperCase() const;
    hkString asLowerCase() const;
    hkString substr(int, int) const;
private:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE hkString::Rep& getRep() const { return *(reinterpret_cast<hkString::Rep*>(m_string) - 1); }
public:
    /* static helpers: Havok 3.1 API (mangled names verified: ?strCmp@hkString@@SAHPBD0@Z etc.) */
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static char HK_CALL toLower(char c);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008B1730 XB1.2.1 0x827BDAE0 PC1.2 0x00709B70 PC1.1 0x00758F20 PC1.0 0x00758F70 XB1.0 ?.
    static int HK_CALL snprintf(char* buf, int n, const char* fmt, ...);
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x008B1720 XB1.2.1 ? PC1.2 0x00709B60 PC1.1 0x00758F10 PC1.0 0x00758F60 XB1.0 ?.
    static int HK_CALL vsnprintf(char* buf, int len, const char* fmt, void* hkargs);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008B1750 XB1.2.1 ? PC1.2 0x00709B90 PC1.1 0x00758F40 PC1.0 0x00758F90 XB1.0 ?.
    static int HK_CALL sprintf(char* buf, const char* fmt, ...);
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x008B1770 XB1.2.1 0x827BDB70 PC1.2 0x00709BB0 PC1.1 0x00758F60 PC1.0 0x00412720 XB1.0 ?.
    static int HK_CALL strCmp(const char* a, const char* b);
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x008B17C0 XB1.2.1 ? PC1.2 0x00709C00 PC1.1 0x00758FB0 PC1.0 0x00758FB0 XB1.0 ?.
    static int HK_CALL strCasecmp(const char* a, const char* b);
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x008B1840 XB1.2.1 ? PC1.2 0x00709C80 PC1.1 0x00759030 PC1.0 0x00759030 XB1.0 ?.
    static void HK_CALL strNcpy(char* dst, const char* src, int n);
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x008B1860 XB1.2.1 0x827BDC98 PC1.2 0x00709CA0 PC1.1 0x00759050 PC1.0 0x00759050 XB1.0 ?.
    static int HK_CALL strLen(const char* s);
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x008B1880 XB1.2.1 ? PC1.2 0x00709CC0 PC1.1 0x00759070 PC1.0 0x00759070 XB1.0 ?.
    static const char* HK_CALL strRchr(const char* haystack, int needle);
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x008B18F0 XB1.2.1 0x827BDCE0 PC1.2 0x00709D30 PC1.1 0x007590E0 PC1.0 0x007590E0 XB1.0 ?.
    static char* HK_CALL strDup(const char* src);
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x008B1890 XB1.2.1 0x827BDCC8 PC1.2 0x00709CD0 PC1.1 0x00759080 PC1.0 0x00759080 XB1.0 ?.
    static void HK_CALL memCpy(void* dst, const void* src, int n);
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x008B18B0 XB1.2.1 ? PC1.2 0x00709CF0 PC1.1 0x007590A0 PC1.0 0x007590A0 XB1.0 ?.
    static void HK_CALL memMove(void* dst, const void* src, int n);
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x008B18C0 XB1.2.1 0x827BDCD8 PC1.2 0x00709D00 PC1.1 0x007590B0 PC1.0 0x007590B0 XB1.0 ?.
    static void HK_CALL memSet(void* dst, int c, int n);
    // Name src: TDU PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static HK_FORCE_INLINE void HK_CALL memCpy16(void* dst, const void* src, int numQuads);
private:
    char* m_string;  // +0x0. Name src: OR PDB

    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static HK_FORCE_INLINE hkString::Rep& getEmptyStringRep() { return *reinterpret_cast<hkString::Rep*>(s_emptyStringRep); }
    static char s_emptyStringRep[];
};


#include <hkbase/string/hkString.inl>

#endif

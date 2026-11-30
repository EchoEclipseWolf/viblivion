// File src: TDU PDB (d:/eden-prog/games/testdrive/dev/libs/xenon/middleware/havok3.1.1/include/common/hkbase/htl/hkstringmapbase.h).
#ifndef HK_SDK_COMMON_HKBASE_HTL_HKSTRINGMAPBASE_H
#define HK_SDK_COMMON_HKBASE_HTL_HKSTRINGMAPBASE_H
#include <hkbase/hkBase.h>
#include <hkmath/hkMath.h>
class Dummy;

// Type location src: TDU PDB.
// CLASS hkStringMapBase. Name src: TDU PDB
class hkStringMapBase
{
public:
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(HK_MEMORY_CLASS_MAP, hkStringMapBase)
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00942B70 XB1.2.1 0x8286D428 PC1.2 0x0079AF00 PC1.1 0x00835B10 PC1.0 0x00835A10 XB1.0 ?.
    hkStringMapBase();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00942BB0 XB1.2.1 ? PC1.2 0x0079AF40 PC1.1 0x00835B50 PC1.0 0x00835A50 XB1.0 ?.
    ~hkStringMapBase();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00942960 XB1.2.1 ? PC1.2 0x0079ACD0 PC1.1 0x008358C0 PC1.0 0x00835800 XB1.0 ?.
    Dummy* getIterator() const;
    // Name src: TDU PDB.
    // FUNCTION PC1.2.1 F0x008B0D30 XB1.2.1 ? PC1.2 0x0079ACF0 PC1.1 0x008358E0 PC1.0 F0x00758580 XB1.0 ?.
    char* getKey(Dummy*) const;
    unsigned long getValue(Dummy*) const;
    // Name src: TDU PDB.
    // FUNCTION PC1.2.1 0x00942980 XB1.2.1 ? PC1.2 0x0079AD10 PC1.1 0x00835900 PC1.0 0x00835820 XB1.0 ?.
    void setValue(Dummy*, unsigned long);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x009429A0 XB1.2.1 ? PC1.2 0x0079AD30 PC1.1 0x00835920 PC1.0 0x00835840 XB1.0 ?.
    Dummy* getNext(Dummy*) const;
    // Name src: TDU PDB.
    // FUNCTION PC1.2.1 F0x008B0D80 XB1.2.1 ? PC1.2 F0x00709220 PC1.1 0x00835950 PC1.0 F0x00758640 XB1.0 ?.
    hkBool isValid(Dummy*) const;
    // Name src: TDU PDB.
    // FUNCTION PC1.2.1 0x009429D0 XB1.2.1 0x8286D190 PC1.2 0x0079AD60 PC1.1 0x00835970 PC1.0 0x00835870 XB1.0 ?.
    void insert(const char*, unsigned long);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00942A80 XB1.2.1 0x8286D2B0 PC1.2 0x0079AE10 PC1.1 0x00835A20 PC1.0 0x00835920 XB1.0 ?.
    Dummy* findKey(const char*) const;
    hkBool hasKey(const char*) const;
    // Name src: TDU PDB.
    // FUNCTION PC1.2.1 0x00942B40 XB1.2.1 0x8286D3F8 PC1.2 0x0079AED0 PC1.1 0x00835AE0 PC1.0 0x008359E0 XB1.0 ?.
    unsigned long getWithDefault(const char*, unsigned long) const;
    // Name src: TDU PDB.
    // FUNCTION PC1.2.1 0x00942B00 XB1.2.1 ? PC1.2 0x0079AE90 PC1.1 0x00835AA0 PC1.0 0x008359A0 XB1.0 ?.
    hkResult get(const char*, unsigned long*) const;
    hkResult remove(const char*);
    void remove(Dummy*);
    int getSize() const;
    hkBool isOk() const;
    // Name src: TDU PDB.
    // FUNCTION PC1.2.1 0x00942BD0 XB1.2.1 0x8286D4C8 PC1.2 0x0079AF60 PC1.1 0x00835B70 PC1.0 0x00835A70 XB1.0 ?.
    void resizeTable(int);
    unsigned long* m_elem;  // +0x0. Name src: TDU PDB
    int m_numElems;  // +0x4. Name src: TDU PDB
    int m_hashMod;  // +0x8. Name src: TDU PDB
};


#endif

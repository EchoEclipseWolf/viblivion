// File src: OR PDB (W:/Altar/Oblivion/Sources/Havok/sdk/include/common/hkbase/class/hkInternalClassMember.h).
// POD mirrors of hkClassMember / hkClassEnum::Item / hkClassEnum for the generated reflection tables: aggregates, so
// the member and enum tables are constant data. Layout: the game tables (member 0x14 bytes, enum item 8, enum 0xC).
#ifndef HK_SDK_HKBASE_CLASS_HKINTERNALCLASSMEMBER_H
#define HK_SDK_HKBASE_CLASS_HKINTERNALCLASSMEMBER_H
#include <hkbase/hkBase.h>
#include <hkmath/hkMath.h>
class hkClass;

// Type location src: inferred.
struct hkInternalClassEnumItem
{
    int m_value;  // +0x0. Name src: FNV PDB
    const char* m_name;  // +0x4. Name src: FNV PDB
};

class hkClassEnum;
// Type location src: inferred.
struct hkInternalClassEnum
{
    const char* m_name;  // +0x0. Name src: FNV PDB
    const hkInternalClassEnumItem* m_items;  // +0x4. Name src: FNV PDB
    int m_numItems;  // +0x8. Name src: FNV PDB
};

// Type location src: TDU PDB.
struct hkInternalClassMember
{
    const char* m_name;  // +0x0. Name src: OR PDB
    const hkClass* m_class;  // +0x4. Name src: OR PDB
    const hkClassEnum* m_enum;  // +0x8. Name src: OR PDB
    unsigned char m_type;  // +0xC. Name src: OR PDB
    unsigned char m_subtype;  // +0xD. Name src: OR PDB
    unsigned short m_cArraySize;  // +0xE. Name src: OR PDB
    unsigned short m_flags;  // +0x10. Name src: OR PDB
    unsigned short m_offset;  // +0x12. Name src: OR PDB
};


#endif

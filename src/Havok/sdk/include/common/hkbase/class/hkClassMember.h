// File src: OR PDB (W:/Altar/Oblivion/Sources/Havok/sdk/include/common/hkbase/class/hkClassMember.h).
#ifndef HK_SDK_COMMON_HKBASE_CLASS_HKCLASSMEMBER_H
#define HK_SDK_COMMON_HKBASE_CLASS_HKCLASSMEMBER_H
#include <hkbase/hkBase.h>
#include <hkmath/hkMath.h>
class hkClass;
class hkClassEnum;
struct hkInternalClassMember;

// Type location src: FNV PDB.
// CLASS hkClassMember. Name src: TDU PDB
class hkClassMember
{
public:
	HK_DECLARE_REFLECTION();
private:
	friend class hkStructureLayout;
public:
    // Type location src: inferred.
    enum Type 
    {
        TYPE_VOID = 0, TYPE_BOOL = 1, TYPE_CHAR = 2, TYPE_INT8 = 3, TYPE_UINT8 = 4, TYPE_INT16 = 5, TYPE_UINT16 = 6, TYPE_INT32 = 7, TYPE_UINT32 = 8, TYPE_INT64 = 9, TYPE_UINT64 = 10, TYPE_REAL = 11, TYPE_VECTOR4 = 12, TYPE_QUATERNION = 13, TYPE_MATRIX3 = 14, TYPE_ROTATION = 15, TYPE_QSTRANSFORM = 16, TYPE_MATRIX4 = 17, TYPE_TRANSFORM = 18, TYPE_ZERO = 19, TYPE_POINTER = 20, TYPE_FUNCTIONPOINTER = 21, TYPE_ARRAY = 22, TYPE_INPLACEARRAY = 23, TYPE_ENUM = 24, TYPE_STRUCT = 25, TYPE_SIMPLEARRAY = 26, TYPE_HOMOGENEOUSARRAY = 27, TYPE_VARIANT = 28, TYPE_MAX = 29
    };
    // Type location src: inferred.
    enum Flags 
    {
        POINTER_OPTIONAL = 1, POINTER_VOIDSTAR = 2, ENUM_8 = 8, ENUM_16 = 16, ENUM_32 = 32, ARRAY_RAWDATA = 64
    };
    // Type location src: inferred.
    enum Range 
    {
        INVALID = 0, DEFAULT = 1, ABS_MIN = 2, ABS_MAX = 4, SOFT_MIN = 8, SOFT_MAX = 16, RANGE_MAX = 32
    };
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE const char* getName() const;
    /* per-type size/alignment table (ClassMemberProperties) */
    // Type location src: inferred.
    struct TypeProperties
    {
        unsigned char m_type;  // Name src: OR PDB
        const char* m_name;  // Name src: OR PDB
        short m_size;  // Name src: FNV PDB
        short m_align;  // Name src: FNV PDB
    };
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE hkClassMember::Type getType() const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE hkClassMember::Type getSubType() const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00940CE0 XB1.2.1 ? PC1.2 0x00799020 PC1.1 0x00833C10 PC1.0 0x00833B50 XB1.0 ?.
    hkClassMember::Type getArrayType() const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00940B80 XB1.2.1 0x8286AB50 PC1.2 0x00798EC0 PC1.1 0x00833AB0 PC1.0 0x008339F0 XB1.0 ?.
    int getSizeInBytes() const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00940C50 XB1.2.1 0x8286AC50 PC1.2 0x00798F90 PC1.1 0x00833B80 PC1.0 0x00833AC0 XB1.0 ?.
    int getAlignment() const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00940CF0 XB1.2.1 0x8286AD28 PC1.2 0x00799030 PC1.1 0x00833C20 PC1.0 0x00833B60 XB1.0 ?.
    int getArrayMemberSize() const;
    // Name src: TDU PDB; inline in the exe (hkInspectProcess _FindMemberItem tests m_class directly).
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE hkBool hasClass() const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x0090D1F0 XB1.2.1 ? PC1.2 F0x007654A0 PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    const hkClass& getStructClass() const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00940B70 XB1.2.1 0x8286AB48 PC1.2 0x00798EA0 PC1.1 0x00833AA0 PC1.0 0x008339E0 XB1.0 ?.
    int getCstyleArraySize() const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x00953130 XB1.2.1 ? PC1.2 0x00798EB0 PC1.1 F0x0077DFD0 PC1.0 F0x007FF190 XB1.0 ?.
    const hkClassEnum& getEnumType() const;
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x00940D20 XB1.2.1 0x8286AD68 PC1.2 0x00799060 PC1.1 0x00833C50 PC1.0 0x00833B90 XB1.0 ?.
    int getEnumValue(const void*) const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE int getOffset() const;
private:
    const char* m_name;  // +0x0. Name src: OR PDB
    const hkClass* m_class;  // +0x4. Name src: OR PDB
    const hkClassEnum* m_enum;  // +0x8. Name src: OR PDB
    hkEnum<hkClassMember::Type,unsigned char> m_type;  // +0xC. Name src: OR PDB
    hkEnum<hkClassMember::Type,unsigned char> m_subtype;  // +0xD. Name src: OR PDB
    short m_cArraySize;  // +0xE. Name src: OR PDB
    unsigned short m_flags;  // +0x10. Name src: OR PDB
    unsigned short m_offset;  // +0x12. Name src: OR PDB
};


#include <hkbase/class/hkClassMember.inl>

#endif

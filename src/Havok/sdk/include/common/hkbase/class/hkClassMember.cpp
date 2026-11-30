// File src: TDU PDB (d:/eden-prog/games/testdrive/dev/libs/xenon/middleware/havok3.1.1/include/common/hkbase/class/hkclassmember.h).

#include <hkbase/class/hkClass.h>
#include <hkbase/class/hkClassEnum.h>
#include <hkbase/class/hkClassMember.h>
#include <hkbase/class/hkInternalClassMember.h>
#include <hkbase/debugutil/hkMonitorStream.h>
#include <hkbase/debugutil/hkStatisticsCollector.h>

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00940B70 XB1.2.1 0x8286AB48 PC1.2 0x00798EA0 PC1.1 0x00833AA0 PC1.0 0x008339E0 XB1.0 ?.
int hkClassMember::getCstyleArraySize() const
{
    return m_cArraySize;
}

// GLOBAL PC1.2.1 0x00AA1EC8 XB1.2.1 ? PC1.2 0x00A85DE8 PC1.1 0x00A64E90 PC1.0 0x00A54280 XB1.0 ? ClassMemberProperties. Name src: Havok 3.1
extern const hkClassMember::TypeProperties ClassMemberProperties[] =
{
    { hkClassMember::TYPE_VOID, "void", -1, -1 },
    { hkClassMember::TYPE_BOOL, "hkBool", 1, 1 },
    { hkClassMember::TYPE_CHAR, "hkChar", 1, 1 },
    { hkClassMember::TYPE_INT8, "hkInt8", 1, 1 },
    { hkClassMember::TYPE_UINT8, "hkUint8", 1, 1 },
    { hkClassMember::TYPE_INT16, "hkInt16", 2, 2 },
    { hkClassMember::TYPE_UINT16, "hkUint16", 2, 2 },
    { hkClassMember::TYPE_INT32, "hkInt32", 4, 4 },
    { hkClassMember::TYPE_UINT32, "hkUint32", 4, 4 },
    { hkClassMember::TYPE_INT64, "hkInt64", 8, 8 },
    { hkClassMember::TYPE_UINT64, "hkUint64", 8, 8 },
    { hkClassMember::TYPE_REAL, "hkReal", 4, 4 },
    { hkClassMember::TYPE_VECTOR4, "hkVector4", 16, 16 },
    { hkClassMember::TYPE_QUATERNION, "hkQuaternion", 16, 16 },
    { hkClassMember::TYPE_MATRIX3, "hkMatrix3", 48, 16 },
    { hkClassMember::TYPE_ROTATION, "hkRotation", 48, 16 },
    { hkClassMember::TYPE_QSTRANSFORM, "hkQsTransform", 48, 16 },
    { hkClassMember::TYPE_MATRIX4, "hkMatrix4", 64, 16 },
    { hkClassMember::TYPE_TRANSFORM, "hkTransform", 64, 16 },
    { hkClassMember::TYPE_ZERO, "hkZero", -1, -1 },
    { hkClassMember::TYPE_POINTER, "hkPointer", 4, 4 },
    { hkClassMember::TYPE_POINTER, "hkFunctionPointer", 4, 4 },
    { hkClassMember::TYPE_ARRAY, "hkArray", 12, 4 },
    { hkClassMember::TYPE_INPLACEARRAY, "hkInplaceArray", -1, -1 },
    { hkClassMember::TYPE_ENUM, "hkEnum", -1, -1 },
    { hkClassMember::TYPE_STRUCT, "hkStruct", -1, -1 },
    { hkClassMember::TYPE_SIMPLEARRAY, "hkSimpleArray", 8, 4 },
    { hkClassMember::TYPE_HOMOGENEOUSARRAY, "hkHomogeneousArray", 12, 4 },
    { hkClassMember::TYPE_VARIANT, "hkVariant", 8, 4 },
    { hkClassMember::TYPE_MAX, "hkTypeMax", -1, -1 },
};

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00940CE0 XB1.2.1 ? PC1.2 0x00799020 PC1.1 0x00833C10 PC1.0 0x00833B50 XB1.0 ?.
hkClassMember::Type hkClassMember::getArrayType() const
{
    return static_cast<Type>(m_subtype.m_storage);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00940B80 XB1.2.1 0x8286AB50 PC1.2 0x00798EC0 PC1.1 0x00833AB0 PC1.0 0x008339F0 XB1.0 ?.
int hkClassMember::getSizeInBytes() const
{
    int nbytes = -1;
    const Type type = getType();
    switch (type)
    {
    case TYPE_BOOL:
    case TYPE_CHAR:
    case TYPE_INT8:
    case TYPE_UINT8:
    case TYPE_INT16:
    case TYPE_UINT16:
    case TYPE_INT32:
    case TYPE_UINT32:
    case TYPE_INT64:
    case TYPE_UINT64:
    case TYPE_REAL:
    case TYPE_VECTOR4:
    case TYPE_QUATERNION:
    case TYPE_MATRIX3:
    case TYPE_ROTATION:
    case TYPE_QSTRANSFORM:
    case TYPE_MATRIX4:
    case TYPE_TRANSFORM:
    case TYPE_POINTER:
    case TYPE_FUNCTIONPOINTER:
    case TYPE_ARRAY:
    case TYPE_SIMPLEARRAY:
    case TYPE_HOMOGENEOUSARRAY:
    case TYPE_VARIANT:
    {
        const int nelem = getCstyleArraySize() ? getCstyleArraySize() : 1;
        nbytes = ClassMemberProperties[type].m_size * nelem;
        break;
    }
    case TYPE_ZERO:
    {
        nbytes = ClassMemberProperties[getSubType()].m_size;
        break;
    }
    case TYPE_ENUM:
    {
        const int nelem = getCstyleArraySize() ? getCstyleArraySize() : 1;
        nbytes = m_flags * nelem / 8;
        break;
    }
    case TYPE_STRUCT:
    {
        const int nelem = getCstyleArraySize() ? getCstyleArraySize() : 1;
        nbytes = getStructClass().getObjectSize() * nelem;
        break;
    }
    default:
        break;
    }
    return nbytes;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00940C50 XB1.2.1 0x8286AC50 PC1.2 0x00798F90 PC1.1 0x00833B80 PC1.0 0x00833AC0 XB1.0 ?.
int hkClassMember::getAlignment() const
{
    unsigned char type = m_type.m_storage;
    if (type == TYPE_ENUM)
    {
        return m_flags / 8;
    }
    if (type == TYPE_ZERO)
    {
        type = m_subtype.m_storage;
        return ClassMemberProperties[type].m_align;
    }
    if (type == TYPE_STRUCT)
    {
        int biggestAlignment = 1;
        for (int i = 0; i < m_class->getNumMembers(); ++i)
        {
            if (m_class->getMember(i).getAlignment() > biggestAlignment)
            {
                biggestAlignment = m_class->getMember(i).getAlignment();
            }
        }
        return biggestAlignment;
    }
    return ClassMemberProperties[type].m_align;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00940CF0 XB1.2.1 0x8286AD28 PC1.2 0x00799030 PC1.1 0x00833C20 PC1.0 0x00833B60 XB1.0 ?.
int hkClassMember::getArrayMemberSize() const
{
    if (getArrayType() == TYPE_ENUM)
    {
        return -1;
    }
    else if (getArrayType() != TYPE_STRUCT)
    {
        return ClassMemberProperties[getArrayType()].m_size;
    }
    else
    {
        return getStructClass().getObjectSize();
    }
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x00940D20 XB1.2.1 0x8286AD68 PC1.2 0x00799060 PC1.1 0x00833C50 PC1.0 0x00833B90 XB1.0 ?.
int hkClassMember::getEnumValue(const void* memberAddress) const
{
    int value = 0;
    switch (getSizeInBytes())
    {
    case 1: value = *static_cast<const signed char*>(memberAddress); break;
    case 2: value = *static_cast<const short*>(memberAddress); break;
    case 4: value = *static_cast<const int*>(memberAddress); break;
    }
    return value;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x0090D1F0 XB1.2.1 ? PC1.2 F0x007654A0 PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
const hkClass& hkClassMember::getStructClass() const
{
    return *m_class;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x00953130 XB1.2.1 ? PC1.2 0x00798EB0 PC1.1 F0x0077DFD0 PC1.0 F0x007FF190 XB1.0 ?.
const hkClassEnum& hkClassMember::getEnumType() const
{
    return *m_enum;
}

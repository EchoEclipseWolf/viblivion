// File src: TDU PDB (d:/eden-prog/games/testdrive/dev/libs/xenon/middleware/havok3.1.1/include/common/hkserialize/util/hkstructurelayout.h).

#include <hkbase/class/hkClass.h>
#include <hkbase/class/hkClassMember.h>
#include <hkbase/debugutil/hkMonitorStream.h>
#include <hkbase/debugutil/hkStatisticsCollector.h>
#include <hkbase/error/hkError.h>
#include <hkbase/memory/hkLocalArray.h>
#include <hkbase/stream/hkOstream.h>
#include <hkserialize/util/hkStructureLayout.h>

// Name src: Havok.
namespace hkSerializerHostDetection
{
	// Type location src: inferred.
	struct EmptyBase
	{
	};

	// Type location src: inferred.
	struct InheritsEmptyBase : public EmptyBase
	{
		int x;  // Name src: FNV PDB
	};

	// Type location src: inferred.
	struct EndPadding
	{
		// Type location src: inferred.
		struct Quad
		{
			// Name src: TDU PDB.
			// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
			Quad() { }
			HK_ALIGN16( int x[4] );
		};

		Quad q;  // Name src: FNV PDB
		int y;  // Name src: FNV PDB
	};

	// Type location src: inferred.
	struct InheritsEndPadding : public EndPadding
	{
		int z;  // Name src: FNV PDB
	};

	static const union { char c[4]; int i; } endianChecker = { { 1, 0, 0, 0 } };
}

// GLOBAL PC1.2.1 0x00A9C288 XB1.2.1 ? PC1.2 0x00A80178 PC1.1 0x00A5EF6C PC1.0 0x00A4E36C XB1.0 ?. Name src: OR PDB
const hkStructureLayout::LayoutRules hkStructureLayout::MsvcWin32LayoutRules = { 4, 1, 0, 1 };
// GLOBAL PC1.2.1 0x00A9C28C XB1.2.1 ? PC1.2 0x00A8017C PC1.1 0x00A5EF70 PC1.0 0x00A4E370 XB1.0 ?. Name src: OR PDB
const hkStructureLayout::LayoutRules hkStructureLayout::MsvcXboxLayoutRules = { 4, 1, 0, 1 };
// GLOBAL PC1.2.1 0x00A9C290 XB1.2.1 ? PC1.2 0x00A80180 PC1.1 0x00A5EF74 PC1.0 0x00A4E374 XB1.0 ?. Name src: OR PDB
const hkStructureLayout::LayoutRules hkStructureLayout::MsvcAmd64LayoutRules = { 8, 1, 0, 1 };
// GLOBAL PC1.2.1 0x00A9C294 XB1.2.1 ? PC1.2 0x00A80184 PC1.1 0x00A5EF78 PC1.0 0x00A4E378 XB1.0 ?. Name src: OR PDB
const hkStructureLayout::LayoutRules hkStructureLayout::MsvcPowerPc32LayoutRules = { 4, 0, 0, 1 };
// GLOBAL PC1.2.1 0x00A9C298 XB1.2.1 ? PC1.2 0x00A80188 PC1.1 0x00A5EF7C PC1.0 0x00A4E37C XB1.0 ?. Name src: OR PDB
const hkStructureLayout::LayoutRules hkStructureLayout::CwPs2LayoutRules = { 4, 1, 0, 1 };
// GLOBAL PC1.2.1 0x00A9C29C XB1.2.1 ? PC1.2 0x00A8018C PC1.1 0x00A5EF80 PC1.0 0x00A4E380 XB1.0 ?. Name src: OR PDB
const hkStructureLayout::LayoutRules hkStructureLayout::CwNgcLayoutRules = { 4, 0, 0, 1 };
// GLOBAL PC1.2.1 0x00A9C2A0 XB1.2.1 ? PC1.2 0x00A80190 PC1.1 0x00A5EF84 PC1.0 0x00A4E384 XB1.0 ?. Name src: OR PDB
const hkStructureLayout::LayoutRules hkStructureLayout::Gcc32Ps2LayoutRules = { 4, 1, 1, 1 };
// GLOBAL PC1.2.1 0x00A9C2A4 XB1.2.1 ? PC1.2 0x00A80194 PC1.1 0x00A5EF88 PC1.0 0x00A4E388 XB1.0 ?. Name src: OR PDB
const hkStructureLayout::LayoutRules hkStructureLayout::Gcc151PspLayoutRules = { 4, 1, 1, 1 };
// GLOBAL PC1.2.1 0x00A9C2A8 XB1.2.1 ? PC1.2 0x00A80198 PC1.1 0x00A5EF8C PC1.0 0x00A4E38C XB1.0 ?. Name src: OR PDB
const hkStructureLayout::LayoutRules hkStructureLayout::Gcc295LinuxLayoutRules = { 4, 1, 0, 0 };
// GLOBAL PC1.2.1 0x00A9C2AC XB1.2.1 ? PC1.2 0x00A8019C PC1.1 0x00A5EF90 PC1.0 0x00A4E390 XB1.0 ?. Name src: OR PDB
const hkStructureLayout::LayoutRules hkStructureLayout::Gcc33LinuxLayoutRules = { 4, 1, 1, 1 };
// GLOBAL PC1.2.1 0x00A9C2B0 XB1.2.1 ? PC1.2 0x00A801A0 PC1.1 0x00A5EF94 PC1.0 0x00A4E394 XB1.0 ?. Name src: OR PDB
const hkStructureLayout::LayoutRules hkStructureLayout::Sn31Ps2LayoutRules = { 4, 1, 0, 0 };
// GLOBAL PC1.2.1 0x00A9C2B4 XB1.2.1 ? PC1.2 0x00A801A4 PC1.1 0x00A5EF98 PC1.0 0x00A4E398 XB1.0 ?. Name src: OR PDB
const hkStructureLayout::LayoutRules hkStructureLayout::Sn10PspLayoutRules = { 4, 1, 0, 1 };
// GLOBAL PC1.2.1 0x00A9C2B8 XB1.2.1 ? PC1.2 0x00A801A8 PC1.1 0x00A5EF9C PC1.0 0x00A4E39C XB1.0 ?. Name src: OR PDB
const hkStructureLayout::LayoutRules hkStructureLayout::Sn393NgcLayoutRules = { 4, 0, 0, 0 };

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00A13200 XB1.2.1 ? PC1.2 0x00A03B20 PC1.1 0x009EA990 PC1.0 0x009D9340 XB1.0 ?.
const hkStructureLayout::LayoutRules hkStructureLayout::HostLayoutRules =
{
	sizeof(void*), // bytes in pointer
	hkSerializerHostDetection::endianChecker.i == 1, // littleEndian
	HK_OFFSET_OF( hkSerializerHostDetection::InheritsEndPadding, z ) != sizeof(hkSerializerHostDetection::EndPadding), // reusePaddingOptimization;
	HK_OFFSET_OF( hkSerializerHostDetection::InheritsEmptyBase, x ) == 0 // emptyBaseClassOptimization
};

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x0090BBA0 XB1.2.1 ? PC1.2 0x00763D80 PC1.1 0x007FDB40 PC1.0 0x007FD9C0 XB1.0 ?.
hkStructureLayout::hkStructureLayout(const LayoutRules& rules)
    : m_rules(rules)
{
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0090BB90 XB1.2.1 ? PC1.2 0x00763D70 PC1.1 0x007FDB30 PC1.0 0x007FD9B0 XB1.0 ?.
hkStructureLayout::hkStructureLayout()
    : m_rules(HostLayoutRules)
{
}

// Name src: TDU map.
// FUNCTION PC1.2.1 0x0090BBB0 XB1.2.1 0x8282D810 PC1.2 0x00763E60 PC1.1 0x007FDB50 PC1.0 0x007FD9D0 XB1.0 ?.
int HK_CALL getLayoutAlignment(
    const hkClassMember& member, hkClassMember::Type memType,
    int bytesInPointer)
{
    int align = -1;
    switch (memType)
    {
        case hkClassMember::TYPE_VOID:
        case hkClassMember::TYPE_BOOL:
        case hkClassMember::TYPE_CHAR:
        case hkClassMember::TYPE_INT8:
        case hkClassMember::TYPE_UINT8:
        case hkClassMember::TYPE_INT16:
        case hkClassMember::TYPE_UINT16:
        case hkClassMember::TYPE_INT32:
        case hkClassMember::TYPE_UINT32:
        case hkClassMember::TYPE_INT64:
        case hkClassMember::TYPE_UINT64:
        case hkClassMember::TYPE_REAL:
        case hkClassMember::TYPE_VECTOR4:
        case hkClassMember::TYPE_QUATERNION:
        case hkClassMember::TYPE_MATRIX3:
        case hkClassMember::TYPE_ROTATION:
        case hkClassMember::TYPE_QSTRANSFORM:
        case hkClassMember::TYPE_MATRIX4:
        case hkClassMember::TYPE_TRANSFORM:
        case hkClassMember::TYPE_ENUM:
            align = member.getAlignment();
            break;

        case hkClassMember::TYPE_POINTER:
        case hkClassMember::TYPE_FUNCTIONPOINTER:
        case hkClassMember::TYPE_ARRAY:
        case hkClassMember::TYPE_SIMPLEARRAY:
        case hkClassMember::TYPE_HOMOGENEOUSARRAY:
        case hkClassMember::TYPE_VARIANT:
            align = bytesInPointer;
            break;

        case hkClassMember::TYPE_ZERO:
            align = getLayoutAlignment(
                member, member.getSubType(), bytesInPointer);
            break;

        case hkClassMember::TYPE_STRUCT:
        {
            int biggestAlign = 1;
            const hkClass& structClass = member.getStructClass();
            for (int i = 0; i < structClass.getNumMembers(); ++i)
            {
                const hkClassMember& structMember = structClass.getMember(i);
                int memberAlign = getLayoutAlignment(
                    structMember, structMember.getType(), bytesInPointer);
                if (memberAlign > biggestAlign)
                {
                    biggestAlign = memberAlign;
                }
            }
            align = biggestAlign;
            break;
        }
    }
    return align;
}

// Name src: Havok 5.1.
// FUNCTION PC1.2.1 0x0090BC80 XB1.2.1 0x8282D8E0 PC1.2 0x00763F30 PC1.1 0x007FDC20 PC1.0 0x007FDAA0 XB1.0 ?.
int HK_CALL computeMemberSize(
    const hkStructureLayout& layout,
    const hkClassMember& member,
    const hkClassMember::Type& type,
    int bytesInPointer)
{
    int size = 0;
    switch (type)
    {
        case hkClassMember::TYPE_BOOL:
        case hkClassMember::TYPE_CHAR:
        case hkClassMember::TYPE_INT8:
        case hkClassMember::TYPE_UINT8:
        case hkClassMember::TYPE_INT16:
        case hkClassMember::TYPE_UINT16:
        case hkClassMember::TYPE_INT32:
        case hkClassMember::TYPE_UINT32:
        case hkClassMember::TYPE_INT64:
        case hkClassMember::TYPE_UINT64:
        case hkClassMember::TYPE_REAL:
        case hkClassMember::TYPE_VECTOR4:
        case hkClassMember::TYPE_QUATERNION:
        case hkClassMember::TYPE_MATRIX3:
        case hkClassMember::TYPE_ROTATION:
        case hkClassMember::TYPE_QSTRANSFORM:
        case hkClassMember::TYPE_MATRIX4:
        case hkClassMember::TYPE_TRANSFORM:
        case hkClassMember::TYPE_ENUM:
            size = member.getSizeInBytes();
            break;

        case hkClassMember::TYPE_POINTER:
        case hkClassMember::TYPE_FUNCTIONPOINTER:
            size = bytesInPointer;
            size *= member.getCstyleArraySize()
                ? member.getCstyleArraySize() : 1;
            break;

        case hkClassMember::TYPE_VARIANT:
            size = bytesInPointer * 2;
            break;

        case hkClassMember::TYPE_ARRAY:
            size = 4;
            /* fall through */
        case hkClassMember::TYPE_SIMPLEARRAY:
            size += bytesInPointer + 4;
            break;

        case hkClassMember::TYPE_STRUCT:
        {
            const hkClass& structClass = member.getStructClass();
            hkLocalArray<int> memberOffsets(structClass.getNumMembers());
            memberOffsets.setSize(structClass.getNumMembers());
            hkLocalArray<int> classSizes(structClass.getInheritanceDepth());
            classSizes.setSize(structClass.getInheritanceDepth());
            size = layout.computeMemberOffsets(
                structClass, memberOffsets.begin(), classSizes.begin());
            size *= member.getCstyleArraySize()
                ? member.getCstyleArraySize() : 1;
            break;
        }

        case hkClassMember::TYPE_ZERO:
        {
            const hkClassMember::Type subType = member.getSubType();
            size = computeMemberSize(
                layout, member, subType, bytesInPointer);
            break;
        }

        case hkClassMember::TYPE_HOMOGENEOUSARRAY:
            size = 2 * bytesInPointer + 4;
            break;

        case hkClassMember::TYPE_INPLACEARRAY:
            break;

        default:
        {
            int descriptionStorage[128];
            char* description = reinterpret_cast<char*>(descriptionStorage);
            hkOstream stream(description, sizeof(descriptionStorage), true);
            stream << "Unknown class member type in structureLayout::getMemberSize().";
            hkError::getInstance().message(
                hkError::MESSAGE_ERROR, 0x50a18b58, description,
                ".\\util\\hkStructureLayout.cpp", 183);
            break;
        }
    }
    return size;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0090C020 XB1.2.1 0x8282DCB8 PC1.2 0x007642D0 PC1.1 0x007FDFC0 PC1.0 0x007FDE40 XB1.0 ?.
int hkStructureLayout::computeMemberOffsets(const hkClass& klass, int* offsetsOut, int* classSizesOut) const
{
    hkArray<const hkClass*> hierarchy;
    {
        const hkClass* c = &klass;
        while (c)
        {
            hierarchy.insertAt(0, hkArray<const hkClass*>(&c, 1, 1));
            c = const_cast<hkClass*>(c)->getParent();
        }
    }

    int currentOffset = 0;
    int currentAlignment = 1;
    int pointerAlign = m_rules.m_bytesInPointer;
    for (int classIndex = 0; classIndex < hierarchy.getSize(); ++classIndex)
    {
        const hkClass& curClass = *hierarchy[classIndex];
        for (int i = 0; i < curClass.getNumInterfaces(); ++i)
        {
            int rem = currentOffset % pointerAlign;
            if (rem)
            {
                currentOffset += pointerAlign - rem;
            }
            currentOffset += pointerAlign;
            if (pointerAlign > currentAlignment)
            {
                currentAlignment = pointerAlign;
            }
        }
        for (int memIndex = 0; memIndex < curClass.getNumDeclaredMembers(); ++memIndex)
        {
            const hkClassMember& mem = curClass.getDeclaredMember(memIndex);
            if (currentOffset == 0 && classIndex != 0 && !m_rules.m_emptyBaseClassOptimization)
            {
                currentOffset = 1;
            }
            int memberAlign = getLayoutAlignment(mem, mem.getType(), m_rules.m_bytesInPointer);
            const hkClassMember::Type mt = mem.getType();
            if (mt == hkClassMember::TYPE_POINTER
                || mt == hkClassMember::TYPE_ARRAY
                || mt == hkClassMember::TYPE_SIMPLEARRAY
                || mt == hkClassMember::TYPE_HOMOGENEOUSARRAY
                || mt == hkClassMember::TYPE_VARIANT)
            {
                memberAlign = m_rules.m_bytesInPointer;
            }
            else if (mem.getType() == hkClassMember::TYPE_ZERO)
            {
                const hkClassMember::Type st = mem.getSubType();
                if (st == hkClassMember::TYPE_POINTER
                    || st == hkClassMember::TYPE_ARRAY
                    || st == hkClassMember::TYPE_SIMPLEARRAY
                    || st == hkClassMember::TYPE_HOMOGENEOUSARRAY
                    || st == hkClassMember::TYPE_VARIANT)
                {
                    memberAlign = m_rules.m_bytesInPointer;
                }
            }
            if (memberAlign > currentAlignment)
            {
                currentAlignment = memberAlign;
            }
            int rem = currentOffset % memberAlign;
            if (rem)
            {
                currentOffset += memberAlign - rem;
            }
            *offsetsOut = currentOffset;
            hkClassMember::Type type = mem.getType();
            offsetsOut++;
            currentOffset += computeMemberSize(*this, mem, type, m_rules.m_bytesInPointer);
        }
        int classSize = currentOffset;
        int rem = currentOffset % currentAlignment;
        if (rem)
        {
            classSize = currentAlignment - rem + currentOffset;
        }
        *classSizesOut = classSize ? classSize : 1;
        classSizesOut++;
        if (!m_rules.m_reusePaddingOptimization)
        {
            currentOffset = classSize;
        }
    }
    int rem = currentOffset % currentAlignment;
    if (rem)
    {
        currentOffset += currentAlignment - rem;
    }
    if (currentOffset == 0)
    {
        currentOffset = 1;
    }
    return currentOffset;
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x0090C290 XB1.2.1 0x8282DFE0 PC1.2 0x00764540 PC1.1 0x007FE230 PC1.0 0x007FE0B0 XB1.0 ?.
void hkStructureLayout::computeMemberOffsetsInplace(hkClass& klass) const
{
    const int numMembers = klass.getNumMembers();
    for (int i = 0; i < numMembers; i++)
    {
        hkClassMember& member = klass.getMember(i);
        if (member.getType() == hkClassMember::TYPE_STRUCT
            || (member.getType() != hkClassMember::TYPE_POINTER && member.getSubType() == hkClassMember::TYPE_STRUCT))
        {
            computeMemberOffsetsInplace(const_cast<hkClass&>(member.getStructClass()));
        }
    }
    hkArray<int> memberOffsets;
    memberOffsets.setSize(numMembers);
    hkArray<int> classSizes;
    classSizes.setSize(klass.getInheritanceDepth());
    computeMemberOffsets(klass, memberOffsets.begin(), classSizes.begin());
    for (int i = 0; i < numMembers; i++)
    {
        hkClassMember& member = klass.getMember(i);
        member.m_offset = static_cast<unsigned short>(memberOffsets[i]);
    }
    hkClass* c = &klass;
    for (int i = classSizes.getSize() - 1; i >= 0; i--)
    {
        c->setObjectSize(classSizes[i]);
        c = c->getParent();
    }
}

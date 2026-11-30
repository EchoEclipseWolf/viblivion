// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkserialize/hkObjectCopier.obj).

#include <hkbase/class/hkClass.h>
#include <hkbase/class/hkClassMember.h>
#include <hkbase/error/hkError.h>
#include <hkbase/memory/hkLocalArray.h>
#include <hkbase/singleton/hkSingleton.h>
#include <hkbase/stream/hkOstream.h>
#include <hkbase/stream/hkOArchive.h>
#include <hkbase/string/hkString.h>
#include <hkbase/types/hkBaseTypes.h>
#include <hkserialize/copier/hkObjectCopier.h>
#include <hkserialize/serialize/hkRelocationInfo.h>

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 F0x00953580 XB1.2.1 ? PC1.2 F0x007AB8D0 PC1.1 F0x0074C690 PC1.0 F0x007C8CD0 XB1.0 ?.
// FUNCTION PC1.2.1 0x00953530 XB1.2.1 0x82880F00 PC1.2 0x007AB880 PC1.1 0x00846520 PC1.0 0x00846410 XB1.0 ?.
hkObjectCopier::hkObjectCopier(const hkStructureLayout& layoutIn, const hkStructureLayout& layoutOut)
    : m_layoutIn(layoutIn), m_layoutOut(layoutOut)
{
    m_byteSwap = m_layoutIn.m_rules.m_littleEndian != m_layoutOut.m_rules.m_littleEndian;
}

/* File statics of the copier with a register calling convention (member in esi / alignment in eax). */

// Name src: TH1 PDB. Number of elements of a member: its C-style array size, or 1.
// FUNCTION PC1.2.1 0x00953560 XB1.2.1 ? PC1.2 0x007AB8B0 PC1.1 0x00846550 PC1.0 0x00846450 XB1.0 ?.
// Number of elements of a member: its C-style array size, or 1.
static int calcCArraySize(const hkClassMember& member)
{
	return member.getCstyleArraySize() ? member.getCstyleArraySize() : 1;
}

extern const hkClass hkClassClass;

// Name src: inferred. Writes count elements of a simple member type.
// FUNCTION PC1.2.1 0x009535B0 XB1.2.1 0x82880F78 PC1.2 0x007AB900 PC1.1 0x00846570 PC1.0 0x00846470 XB1.0 ?.
// File static of hkObjectCopier.cpp, register convention: type in eax, count in ecx, element size in edx. Writes count elements of a simple member type.
static void writeSimpleArray(int count, hkOArchive& oa, int elemSize, const void* data, int type)
{
    switch (type)
    {
        case hkClassMember::TYPE_VECTOR4: case hkClassMember::TYPE_QUATERNION: case hkClassMember::TYPE_MATRIX3: case hkClassMember::TYPE_ROTATION:
        case hkClassMember::TYPE_QSTRANSFORM: case hkClassMember::TYPE_MATRIX4: case hkClassMember::TYPE_TRANSFORM:
            count *= (unsigned int)elemSize / 4;
            elemSize = 4;
            // fall through
        case hkClassMember::TYPE_BOOL: case hkClassMember::TYPE_CHAR: case hkClassMember::TYPE_INT8: case hkClassMember::TYPE_UINT8:
        case hkClassMember::TYPE_INT16: case hkClassMember::TYPE_UINT16: case hkClassMember::TYPE_INT32: case hkClassMember::TYPE_UINT32:
        case hkClassMember::TYPE_INT64: case hkClassMember::TYPE_UINT64: case hkClassMember::TYPE_REAL: case hkClassMember::TYPE_ENUM:
            oa.writeArrayGeneric(data, elemSize, count);
            break;
        case hkClassMember::TYPE_POINTER: case hkClassMember::TYPE_FUNCTIONPOINTER: case hkClassMember::TYPE_ARRAY: case hkClassMember::TYPE_INPLACEARRAY:
        case hkClassMember::TYPE_STRUCT: case hkClassMember::TYPE_SIMPLEARRAY: case hkClassMember::TYPE_HOMOGENEOUSARRAY: case hkClassMember::TYPE_VARIANT:
            ;  // the release build compiles the assert here away; falls through to the error
        default:
            do {
                char buffer[512];
                hkOstream error(buffer, sizeof(buffer), true);
                error << "Unknown array member type found!";
                hkError::getInstance().message(hkError::MESSAGE_ERROR, 0x747e1e03, buffer, ".\\copier\\hkObjectCopier.cpp", 0xdc);
            } while (0);
            break;
    }
}

// Name src: OR PDB. Writes zero bytes for a member the input class lacks (one member's size in the output layout). Args src: FNV PDB.
// FUNCTION PC1.2.1 0x009537F0 XB1.2.1 0x828812C8 PC1.2 0x007ABB40 PC1.1 0x008467B0 PC1.0 0x008466B0 XB1.0 ?.
// Writes zero bytes for a member the input class lacks (one member's size in the output layout).
void hkObjectCopier::writeZero(hkOArchive& oa, const hkClassMember& memberOut)
{
    int size = 0;
    const hkClassMember::Type type = memberOut.getSubType();
    switch (type)
    {
        case hkClassMember::TYPE_BOOL: case hkClassMember::TYPE_CHAR: case hkClassMember::TYPE_INT8: case hkClassMember::TYPE_UINT8:
        case hkClassMember::TYPE_INT16: case hkClassMember::TYPE_UINT16: case hkClassMember::TYPE_INT32: case hkClassMember::TYPE_UINT32:
        case hkClassMember::TYPE_INT64: case hkClassMember::TYPE_UINT64: case hkClassMember::TYPE_REAL: case hkClassMember::TYPE_VECTOR4:
        case hkClassMember::TYPE_QUATERNION: case hkClassMember::TYPE_MATRIX3: case hkClassMember::TYPE_ROTATION: case hkClassMember::TYPE_QSTRANSFORM:
        case hkClassMember::TYPE_MATRIX4: case hkClassMember::TYPE_TRANSFORM:
        case hkClassMember::TYPE_ENUM:
            size = memberOut.getSizeInBytes();
            break;
        case hkClassMember::TYPE_POINTER: case hkClassMember::TYPE_FUNCTIONPOINTER:
            size = m_layoutOut.m_rules.m_bytesInPointer * (memberOut.getCstyleArraySize() ? memberOut.getCstyleArraySize() : 1);
            break;
        case hkClassMember::TYPE_ARRAY: case hkClassMember::TYPE_INPLACEARRAY: case hkClassMember::TYPE_SIMPLEARRAY: case hkClassMember::TYPE_HOMOGENEOUSARRAY:
            if (type == hkClassMember::TYPE_HOMOGENEOUSARRAY) size = m_layoutOut.m_rules.m_bytesInPointer;
            size = size + m_layoutOut.m_rules.m_bytesInPointer + 4;
            if (type == hkClassMember::TYPE_ARRAY) size += 4;
            break;
        case hkClassMember::TYPE_STRUCT:
        {
            const hkClass& klass = memberOut.getStructClass();
            const int n = memberOut.getCstyleArraySize() ? memberOut.getCstyleArraySize() : 1;
            size = klass.getObjectSize() * n;
            break;
        }
        case hkClassMember::TYPE_VARIANT:
            size = m_layoutOut.m_rules.m_bytesInPointer * (memberOut.getCstyleArraySize() ? memberOut.getCstyleArraySize() : 1) * 2;
            break;
        default:
            do {
                char buffer[512];
                hkOstream error(buffer, sizeof(buffer), true);
                error << "Unknown class member type found!";
                hkError::getInstance().message(hkError::MESSAGE_ERROR, 0x5ef4e5a4, buffer, ".\\copier\\hkObjectCopier.cpp", 0xa3);
            } while (0);
            break;
    }
    hkLocalArray<char> zero(size);
    zero.setSize(size, char(0));
    oa.writeRaw(zero.begin(), size);
}

// Name src: TH1 PDB. Pads the writer with zero bytes up to the next multiple of pad.
// FUNCTION PC1.2.1 0x009536D0 XB1.2.1 0x82881130 PC1.2 0x007ABA20 PC1.1 0x00846690 PC1.0 0x00846590 XB1.0 ?.
// Pads the writer with zero bytes up to the next multiple of pad.
static void padUp(hkStreamWriter* w, int pad)
{
	const int offset = w->tell();
	hkLocalArray<char> padding(pad);
	padding.setSize(pad, char(0));
	const int mispad = offset & (pad - 1);
	if (mispad)
	{
		w->write(padding.begin(), pad - mispad);
	}
}

// Name src: OR PDB. Body pass, 16-byte pad, extras pass, 16-byte pad. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x00954620 XB1.2.1 0x82882158 PC1.2 0x007AC970 PC1.1 0x008475E0 PC1.0 0x008474E0 XB1.0 ?.
// Vtable slot 2. Body pass, 16-byte pad, extras pass, 16-byte pad.
hkResult hkObjectCopier::copyObject(const void* dataIn, const hkClass& klassIn, hkStreamWriter* dataOut, const hkClass& klassOut, hkRelocationInfo& reloc)
{
	hkOArchive oa(dataOut, m_byteSwap);
	const int classStart = saveBody(dataIn, klassIn, oa, klassOut);
	padUp(dataOut, 16);
	saveExtras(dataIn, klassIn, oa, klassOut, classStart, reloc);
	padUp(dataOut, 16);
	return oa.isOk() ? HK_SUCCESS : HK_FAILURE;
}

// Name src: OR PDB. Writes the fixed-size body of one object member by member; returns the body start. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x00953A70 XB1.2.1 0x82881580 PC1.2 0x007ABDC0 PC1.1 0x00846A30 PC1.0 0x00846930 XB1.0 ?.
// Writes the fixed-size body of one object member by member; returns the body start.
int hkObjectCopier::saveBody(const void* dataIn, const hkClass& klassIn, hkOArchive& oa, const hkClass& klassOut)
{
    hkStreamWriter* writer = oa.getStreamWriter();
    const int classStart = writer->tell();
    for (int i = 0; i < klassOut.getNumMembers(); ++i)
    {
        const hkClassMember& mout = klassOut.getMember(i);
        writer->seek(classStart + mout.getOffset(), hkStreamWriter::STREAM_SET);
        const hkClassMember* min = klassIn.getMemberByName(mout.getName());
        if (!min || min->getType() != mout.getType() || min->getSubType() != mout.getSubType())
        {
            klassOut.getDefault(i, writer);
            continue;
        }
        const char* src = (const char*)dataIn + min->getOffset();
        switch (mout.getType())
        {
            case hkClassMember::TYPE_BOOL: case hkClassMember::TYPE_CHAR: case hkClassMember::TYPE_INT8: case hkClassMember::TYPE_UINT8:
            case hkClassMember::TYPE_INT16: case hkClassMember::TYPE_UINT16: case hkClassMember::TYPE_INT32: case hkClassMember::TYPE_UINT32:
            case hkClassMember::TYPE_INT64: case hkClassMember::TYPE_UINT64: case hkClassMember::TYPE_REAL: case hkClassMember::TYPE_VECTOR4:
            case hkClassMember::TYPE_QUATERNION: case hkClassMember::TYPE_MATRIX3: case hkClassMember::TYPE_ROTATION: case hkClassMember::TYPE_QSTRANSFORM:
            case hkClassMember::TYPE_MATRIX4: case hkClassMember::TYPE_TRANSFORM: case hkClassMember::TYPE_ENUM:
            {
                const int numIn = min->getCstyleArraySize() ? min->getCstyleArraySize() : 1;
                const int numOut = mout.getCstyleArraySize() ? mout.getCstyleArraySize() : 1;
                int count = numIn < numOut ? numIn : numOut;
                const int type = mout.getType();
                writeSimpleArray(count, oa, mout.getSizeInBytes() / numOut, src, type);
                break;
            }
            case hkClassMember::TYPE_ZERO:
                writeZero(oa, mout);
                break;
            case hkClassMember::TYPE_POINTER: case hkClassMember::TYPE_FUNCTIONPOINTER:
            {
                int n = calcCArraySize(mout);
                hkUint32 zero[2] = { 0, 0 };
                for (; n > 0; --n)
                {
                    oa.writeRaw(zero, m_layoutOut.m_rules.m_bytesInPointer);
                }
                break;
            }
            case hkClassMember::TYPE_ARRAY: case hkClassMember::TYPE_INPLACEARRAY: case hkClassMember::TYPE_SIMPLEARRAY: case hkClassMember::TYPE_HOMOGENEOUSARRAY:
            {
                hkUint32 size;
                if (mout.getType() == hkClassMember::TYPE_HOMOGENEOUSARRAY)
                {
                    hkUint32 classZero[2] = { 0, 0 };
                    oa.writeArrayGeneric(classZero, m_layoutOut.m_rules.m_bytesInPointer, 1);
                    size = ((const hkUint32*)src)[2];
                }
                else
                {
                    size = ((const hkUint32*)src)[1];
                }
                hkUint32 zero[2] = { 0, 0 };
                oa.writeArrayGeneric(zero, m_layoutOut.m_rules.m_bytesInPointer, 1);
                oa.write32(size);
                if (mout.getType() == hkClassMember::TYPE_ARRAY)
                {
                    oa.write32(size | 0xc0000000);
                }
                break;
            }
            case hkClassMember::TYPE_STRUCT:
            {
                const hkClass& structIn = min->getStructClass();
                const hkClass& structOut = mout.getStructClass();
                const int countOut = calcCArraySize(mout);
                const int countIn = calcCArraySize(*min);
                const int count = countIn < countOut ? countIn : countOut;
                for (int n = 0; n < count; ++n)
                {
                    const char* obj = src + structIn.getObjectSize() * n;
                    saveBody(obj, structIn, oa, structOut);
                }
                break;
            }
            case hkClassMember::TYPE_VARIANT:
            {
                hkUint32 zero[4] = { 0, 0, 0, 0 };
                const int countOut = calcCArraySize(mout);
                const int countIn = calcCArraySize(*min);
                const int count = countIn < countOut ? countIn : countOut;
                for (int n = 0; n < count; ++n)
                {
                    oa.writeArrayGeneric(zero, m_layoutOut.m_rules.m_bytesInPointer, 2);
                }
                break;
            }
            default:
                do {
                    char buffer[512];
                    hkOstream error(buffer, sizeof(buffer), true);
                    error << "Unknown member type found!";
                    hkError::getInstance().message(hkError::MESSAGE_ERROR, 0x641e3e03, buffer, ".\\copier\\hkObjectCopier.cpp", 0x162);
                } while (0);
                break;
        }
    }
    oa.getStreamWriter()->seek(classStart + klassOut.getObjectSize(), hkStreamWriter::STREAM_SET);
    return classStart;
}

// Name src: OR PDB. Writes the out-of-line data (strings, arrays, pointed objects) and records fix-ups. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x00953E10 XB1.2.1 0x82881930 PC1.2 0x007AC160 PC1.1 0x00846DD0 PC1.0 0x00846CD0 XB1.0 ?.
void hkObjectCopier::saveExtras(const void* dataIn, const hkClass& klassIn, hkOArchive& dataOut, const hkClass& klassOut, int classStart, hkRelocationInfo& fixups)
{
    if (klassOut.hasVtable())
    {
        fixups.addFinish(classStart, klassOut.getName());
    }
    for (int i = 0; i < klassOut.getNumMembers(); ++i)
    {
        const hkClassMember& mout = klassOut.getMember(i);
        const hkClassMember* min = klassIn.getMemberByName(mout.getName());
        if (!min) continue;
        const char* src = (const char*)dataIn + min->getOffset();
        if (min->getType() != mout.getType() || min->getSubType() != mout.getSubType()) continue;
        switch (mout.getType())
        {
            case hkClassMember::TYPE_BOOL: case hkClassMember::TYPE_CHAR: case hkClassMember::TYPE_INT8: case hkClassMember::TYPE_UINT8:
            case hkClassMember::TYPE_INT16: case hkClassMember::TYPE_UINT16: case hkClassMember::TYPE_INT32: case hkClassMember::TYPE_UINT32:
            case hkClassMember::TYPE_INT64: case hkClassMember::TYPE_UINT64: case hkClassMember::TYPE_REAL: case hkClassMember::TYPE_VECTOR4:
            case hkClassMember::TYPE_QUATERNION: case hkClassMember::TYPE_MATRIX3: case hkClassMember::TYPE_ROTATION: case hkClassMember::TYPE_QSTRANSFORM:
            case hkClassMember::TYPE_MATRIX4: case hkClassMember::TYPE_TRANSFORM: case hkClassMember::TYPE_ZERO: case hkClassMember::TYPE_FUNCTIONPOINTER:
            case hkClassMember::TYPE_ENUM:
            {
                break;
            }
            case hkClassMember::TYPE_POINTER:
            {
                const int countOut = calcCArraySize(mout);
                const int countIn = calcCArraySize(*min);
                const int count = hkMath::min2(countIn, countOut);
                for (int n = 0; n < count; ++n)
                {
                    void* ptr = *(void**)(src + m_layoutIn.m_rules.m_bytesInPointer * n);
                    if (ptr)
                    {
                        const int from = mout.getOffset() + m_layoutOut.m_rules.m_bytesInPointer * n;
                        if (mout.getSubType() == hkClassMember::TYPE_CHAR)
                        {
                            fixups.addLocal(from + classStart, dataOut.getStreamWriter()->tell());
                            dataOut.writeRaw(ptr, hkString::strLen((const char*)ptr) + 1);
                        }
                        else
                        {
                            const hkClass* ptrClass = (min->getSubType() == hkClassMember::TYPE_STRUCT) ? &mout.getStructClass() : HK_NULL;
                            fixups.addGlobal(from + classStart, ptr, ptrClass);
                        }
                    }
                }
                break;
            }
            case hkClassMember::TYPE_ARRAY: case hkClassMember::TYPE_INPLACEARRAY: case hkClassMember::TYPE_SIMPLEARRAY:
            {
                const hkArray<char>& arr = *(const hkArray<char>*)src;
                if (arr.getSize() != 0)
                {
                    if (mout.getSubType() == hkClassMember::TYPE_POINTER)
                    {
                        hkStreamWriter* writer = dataOut.getStreamWriter();
                        const int memberOffset = mout.getOffset();
                        fixups.addLocal(memberOffset + classStart, writer->tell());
                        hkUint32 zero[2] = { 0, 0 };
                        for (int n = 0; n < arr.getSize(); ++n)
                        {
                            const hkClass& ptrClass = min->getStructClass();
                            fixups.addGlobal(dataOut.getStreamWriter()->tell(), (*(void***)src)[n], &ptrClass);
                            dataOut.writeRaw(zero, m_layoutOut.m_rules.m_bytesInPointer);
                        }
                    }
                    else if (mout.getSubType() == hkClassMember::TYPE_STRUCT)
                    {
                        const int start = dataOut.getStreamWriter()->tell();
                        fixups.addLocal(mout.getOffset() + classStart, start);
                        const hkClass& structIn = min->getStructClass();
                        const hkClass& structOut = mout.getStructClass();
                        const char* data = arr.begin();
                        for (int n = 0; n < arr.getSize(); ++n)
                        {
                            saveBody(data + structIn.getObjectSize() * n, structIn, dataOut, structOut);
                        }
                        for (int n = 0; n < arr.getSize(); ++n)
                        {
                            saveExtras(data + structIn.getObjectSize() * n, structIn, dataOut, structOut, start + structOut.getObjectSize() * n, fixups);
                        }
                    }
                    else if (mout.getSubType() == hkClassMember::TYPE_VARIANT)
                    {
                        const int start = dataOut.getStreamWriter()->tell();
                        fixups.addLocal(mout.getOffset() + classStart, start);
                        for (int n = 0; n < arr.getSize(); ++n)
                        {
                            const hkUint32 zero[4] = { 0, 0, 0, 0 };
                            dataOut.writeArrayGeneric(zero, m_layoutOut.m_rules.m_bytesInPointer, 2);
                        }
                        for (int n = 0; n < arr.getSize(); ++n)
                        {
                            const int from = m_layoutOut.m_rules.m_bytesInPointer * n * 2;
                            fixups.addGlobal(start + from, ((const hkVariant*)arr.begin())[n].m_object, ((const hkVariant*)arr.begin())[n].m_class);
                            fixups.addGlobal(start + from + m_layoutOut.m_rules.m_bytesInPointer, (void*)((const hkVariant*)arr.begin())[n].m_class, &hkClassClass);
                        }
                    }
                    else
                    {
                        hkStreamWriter* writer = dataOut.getStreamWriter();
                        const int memberOffset = mout.getOffset();
                        fixups.addLocal(memberOffset + classStart, writer->tell());
                        const int type = mout.getSubType();
                        writeSimpleArray(((const int*)src)[1], dataOut, mout.getArrayMemberSize(), ((const char* const*)src)[0], type);
                    }
                }
                break;
            }
            case hkClassMember::TYPE_HOMOGENEOUSARRAY:
            {
                const hkClass* srcClass = *(const hkClass* const*)src;
                const hkClass* dstClass = lookupClass(*srcClass);
                if (!dstClass) break;
                fixups.addGlobal(mout.getOffset() + classStart, *(void* const*)src, &hkClassClass);
                const int start = dataOut.getStreamWriter()->tell();
                fixups.addLocal(mout.getOffset() + m_layoutOut.m_rules.m_bytesInPointer + classStart, start);
                const char* data = ((const char* const*)src)[1];
                for (int n = 0; n < ((const int*)src)[2]; ++n)
                {
                    saveBody(data + srcClass->getObjectSize() * n, *srcClass, dataOut, *dstClass);
                }
                for (int n = 0; n < ((const int*)src)[2]; ++n)
                {
                    saveExtras(data + srcClass->getObjectSize() * n, *srcClass, dataOut, *dstClass, start + dstClass->getObjectSize() * n, fixups);
                }
                break;
            }
            case hkClassMember::TYPE_STRUCT:
            {
                const hkClass& structIn = min->getStructClass();
                const hkClass& structOut = mout.getStructClass();
                const int base = mout.getOffset() + classStart;
                const int countIn = calcCArraySize(*min);
                const int countOut = calcCArraySize(mout);
                const int count = hkMath::min2(countIn, countOut);
                for (int n = 0; n < count; ++n)
                {
                    const char* obj = src + structIn.getObjectSize() * n;
                    saveExtras(obj, structIn, dataOut, structOut, base + structOut.getObjectSize() * n, fixups);
                }
                break;
            }
            case hkClassMember::TYPE_VARIANT:
            {
                const int countIn = calcCArraySize(*min);
                const int countOut = calcCArraySize(mout);
                const int count = hkMath::min2(countIn, countOut);
                for (int n = 0; n < count; ++n)
                {
                    void* obj = *(void**)(src + m_layoutIn.m_rules.m_bytesInPointer * n * 2);
                    const hkClass* klass = *(const hkClass**)(src + m_layoutIn.m_rules.m_bytesInPointer * (n * 2 + 1));
                    if (obj && klass)
                    {
                        const int from = mout.getOffset() + classStart + m_layoutOut.m_rules.m_bytesInPointer * n * 2;
                        fixups.addGlobal(from, obj, klass);
                        fixups.addGlobal(mout.getOffset() + classStart + m_layoutOut.m_rules.m_bytesInPointer * (n * 2 + 1), (void*)klass, &hkClassClass);
                    }
                }
                break;
            }
            default:
                do {
                    char buffer[512];
                    hkOstream error(buffer, sizeof(buffer), true);
                    error << "Unknown member type found!";
                    hkError::getInstance().message(hkError::MESSAGE_ERROR, 0x641e3e05, buffer, ".\\copier\\hkObjectCopier.cpp", 0x26c);
                } while (0);
                break;
        }
        padUp(dataOut.getStreamWriter(), 16);
    }
}

// FUNCTION PC1.2.1 F0x004BFC40 XB1.2.1 ? PC1.2 F0x0070B960 PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
hkObjectCopier::~hkObjectCopier()
{
}

// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkserialize/hkXmlObjectWriter.obj).

#include <hkbase/class/hkClass.h>
#include <hkbase/class/hkClassEnum.h>
#include <hkbase/class/hkClassMember.h>
#include <hkbase/error/hkError.h>
#include <hkbase/stream/hkOstream.h>
#include <hkbase/stream/hkStreamWriter.h>
#include <hkbase/stream/hkOArchive.h>
#include <hkserialize/serialize/xml/hkXmlObjectWriter.h>


// Name src: OR PDB.
// FUNCTION PC1.2.1 0x009414C0 XB1.2.1 0x8286B7C0 PC1.2 0x00799830 PC1.1 0x00834420 PC1.0 0x00834360 XB1.0 ?.
hkResult hkXmlObjectWriter::base64write(hkStreamWriter* writer, const void* buffer, int len)
{
    const char code[64] = {
        'A','B','C','D','E','F','G','H','I','J','K','L','M','N','O','P',
        'Q','R','S','T','U','V','W','X','Y','Z',
        'a','b','c','d','e','f','g','h','i','j','k','l','m','n','o','p',
        'q','r','s','t','u','v','w','x','y','z',
        '0','1','2','3','4','5','6','7','8','9','+','/'
    };
    const hkUint8* current = static_cast<const hkUint8*>(buffer);
    hkOArchive archive(writer, false);
    int groupsUntilNewline = 19;
    while (len > 0)
    {
        hkUint8 input[3] = { 0 };
        int inputSize;
        if (len >= 3)
        {
            inputSize = 3;
        }
        else
        {
            inputSize = len;
        }
        hkString::memCpy(input, current, inputSize);
        char output[4];
        output[0] = code[input[0] >> 2];
        output[1] = code[((input[0] & 3) << 4) | (input[1] >> 4)];
        output[2] = code[((input[1] & 15) << 2) | (input[2] >> 6)];
        output[3] = code[input[2] & 63];
        current += inputSize;
        len -= inputSize;
        if (inputSize >= 3)
        {
            archive.writeRaw(output, 4);
            --groupsUntilNewline;
            if (groupsUntilNewline == 0)
            {
                archive.writeRaw("\n", 1);
                groupsUntilNewline = 19;
            }
            if (!writer->isOk())
            {
                return HK_FAILURE;
            }
        }
        else
        {
            switch (inputSize)
            {
            case 1:
                output[3] = '=';
                output[2] = '=';
                archive.writeRaw(output, 4);
                break;
            case 2:
                output[3] = '=';
                archive.writeRaw(output, 4);
                break;
            }
            break;
        }
    }
    return HK_SUCCESS;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00941B00 XB1.2.1 0x8286C050 PC1.2 0x00799E70 PC1.1 0x00834A60 PC1.0 0x008349A0 XB1.0 ?.
hkResult hkXmlObjectWriter::writeRaw(hkStreamWriter* writer, const void* data, int size)
{
    hkOstream stream(writer);
    stream.printf("\n%s<hkrawdata size=\"%i\"><![CDATA[\n", m_indent.m_data, size);
    const hkResult result = base64write(writer, data, size);
    stream.printf("\n]]></hkrawdata>");
    return result;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00941B70 XB1.2.1 0x8286C0C8 PC1.2 0x00799EE0 PC1.1 0x00834AD0 PC1.0 0x00834A10 XB1.0 ?.
void hkXmlObjectWriter::ignoreObject(const void* address)
{
    m_nameFromAddress.insert((unsigned long)address, 0);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00941DD0 XB1.2.1 0x8286C3A8 PC1.2 0x0079A140 PC1.1 0x00834D30 PC1.0 0x00834C70 XB1.0 ?.
hkString hkXmlObjectWriter::addressToName(const void* address)
{
    hkString name;
    int index = 0;
    if (address)
    {
        index = m_nameFromAddress.getWithDefault((unsigned long)address, (unsigned long)-1);
        if (index == -1)
        {
            index = m_nameFromAddress.m_numElems + 1;
            m_nameFromAddress.insert((unsigned long)address, index);
        }
    }
    if (index)
    {
        name.printf("#%04i", index);
    }
    else
    {
        name = "null";
    }
    return name;
}

void HK_CALL writeMember(hkArray<char>& indent, const hkClassMember& member, const void* data, hkOstream& stream, hkXmlObjectWriter& objectWriter);
extern const hkClass hkClassClass;

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x009428A0 XB1.2.1 0x8286CF98 PC1.2 0x0079AC10 PC1.1 0x00835800 PC1.0 0x00835740 XB1.0 ?.
hkResult hkXmlObjectWriter::writeObject(hkStreamWriter* writer, const void* data, const hkClass& klass, hkRelocationInfo& relocations)
{
    hkOstream stream(writer);
    for (int i = 0; i < klass.getNumMembers(); ++i)
    {
        writeMember(m_indent, klass.getMember(i), data, stream, *this);
    }
    return stream.isOk() ? HK_SUCCESS : HK_FAILURE;
}

// 1.
// Name src: TDU map.
// FUNCTION PC1.2.1 0x00941B90 XB1.2.1 0x8286C0D8 PC1.2 0x00799F00 PC1.1 0x00834AF0 PC1.0 0x00834A30 XB1.0 ?.
static void adjustIndent(hkArray<char>& indent, int delta)
{
    const int size = indent.getSize() + delta + 1;
    if (size > indent.m_size)
    {
        int oldSize = indent.m_size;
        if (indent.getCapacity() < size)
        {
            int grown = indent.getCapacity() * 2;
            hkArrayUtil::_reserve(&indent, size >= grown ? size : grown, 1);
        }
        for (int i = oldSize; i < size; ++i)
        {
            indent.m_data[i] = '\t';
        }
    }
    indent.m_size = size;
    indent[indent.getSize() - 1] = 0;
    indent.popBack();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00941DB0 XB1.2.1 0x8286C338 PC1.2 0x0079A120 PC1.1 0x00834D10 PC1.0 0x00834C50 XB1.0 ?.
void hkXmlObjectWriter::adjustIndent(int delta)
{
    ::adjustIndent(m_indent, delta);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00941BF0 XB1.2.1 0x8286C178 PC1.2 0x00799F60 PC1.1 0x00834B50 PC1.0 0x00834A90 XB1.0 ?.
void hkXmlObjectWriter::beginObject(hkStreamWriter* writer, const char* name, const char* className)
{
    hkOstream stream(writer);
    stream.printf("\n%s<hkobject", m_indent.begin());
    if (className)
    {
        stream.printf(" class=\"%s\"", className);
    }
    if (name)
    {
        stream.printf(" name=\"%s\"", name);
    }
    stream.printf(">");
    ::adjustIndent(m_indent, 1);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00941C90 XB1.2.1 0x8286C218 PC1.2 0x0079A000 PC1.1 0x00834BF0 PC1.0 0x00834B30 XB1.0 ?.
void hkXmlObjectWriter::endObject(hkStreamWriter* writer)
{
    ::adjustIndent(m_indent, -1);
    hkOstream stream(writer);
    stream.printf("\n%s</hkobject>", m_indent.begin());
}

// ). Writes one embedded struct value member by member.
// Name src: TDU map.
// FUNCTION PC1.2.1 0x00941CE0 XB1.2.1 0x8286C280 PC1.2 0x0079A050 PC1.1 0x00834C40 PC1.0 0x00834B80 XB1.0 ?.
static int writeStruct(hkArray<char>& indent, const hkClass& klass, const void* data, hkOstream& stream, hkXmlObjectWriter& objectWriter)
{
    stream.printf("\n%s<hkobject>", indent.begin());
    adjustIndent(indent, 1);
    for (int i = 0; i < klass.getNumMembers(); ++i)
    {
        writeMember(indent, klass.getMember(i), data, stream, objectWriter);
    }
    adjustIndent(indent, -1);
    stream.printf("\n%s</hkobject>", indent.begin());
    return 0;
}

// Cpp "writeFundamental" step). TYPE_POINTER asks the writer for the "#0001"-style name (vtable slot 4 =
// nameFromAddress).
// Name src: TDU map.
// FUNCTION PC1.2.1 0x00941760 XB1.2.1 0x8286BB70 PC1.2 0x00799AD0 PC1.1 0x008346C0 PC1.0 0x00834600 XB1.0 ?.
static void writePodMember(hkClassMember::Type type, const void* value, hkOstream& out, hkXmlObjectWriter& writer)
{
    switch (type)
    {
        case hkClassMember::TYPE_BOOL:
            out << (*static_cast<const char*>(value) ? "true" : "false");
            break;
        case hkClassMember::TYPE_CHAR:
            out.printf("%c", *static_cast<const signed char*>(value));
            break;
        case hkClassMember::TYPE_INT8:
            out.printf("%i", *static_cast<const signed char*>(value));
            break;
        case hkClassMember::TYPE_UINT8:
            out.printf("%u", *static_cast<const unsigned char*>(value));
            break;
        case hkClassMember::TYPE_INT16:
            out.printf("%i", *static_cast<const short*>(value));
            break;
        case hkClassMember::TYPE_UINT16:
            out.printf("%u", *static_cast<const unsigned short*>(value));
            break;
        case hkClassMember::TYPE_INT32:
            out.printf("%i", *static_cast<const int*>(value));
            break;
        case hkClassMember::TYPE_UINT32:
            out.printf("%u", *static_cast<const unsigned int*>(value));
            break;
        case hkClassMember::TYPE_INT64:
            out.printf("%I64i", *static_cast<const __int64*>(value));
            break;
        case hkClassMember::TYPE_UINT64:
            out.printf("%I64u", *static_cast<const unsigned __int64*>(value));
            break;
        case hkClassMember::TYPE_REAL:
            out.printf("%f", static_cast<double>(*static_cast<const float*>(value)));
            break;
        case hkClassMember::TYPE_VECTOR4:
        case hkClassMember::TYPE_QUATERNION:
        {
            const float* f = static_cast<const float*>(value);
            out.printf("(%f %f %f %f)", (double)f[0], (double)f[1], (double)f[2], (double)f[3]);
            break;
        }
        case hkClassMember::TYPE_MATRIX3:
        case hkClassMember::TYPE_ROTATION:
        {
            const float* f = static_cast<const float*>(value);
            out.printf("(%f %f %f)", (double)f[0], (double)f[1], (double)f[2]);
            out.printf("(%f %f %f)", (double)f[4], (double)f[5], (double)f[6]);
            out.printf("(%f %f %f)", (double)f[8], (double)f[9], (double)f[10]);
            break;
        }
        case hkClassMember::TYPE_QSTRANSFORM:
        {
            const float* f = static_cast<const float*>(value);
            out.printf("(%f %f %f)", (double)f[0], (double)f[1], (double)f[2]);
            out.printf("(%f %f %f %f)", (double)f[4], (double)f[5], (double)f[6], (double)f[7]);
            out.printf("(%f %f %f)", (double)f[8], (double)f[9], (double)f[10]);
            break;
        }
        case hkClassMember::TYPE_MATRIX4:
        {
            const float* f = static_cast<const float*>(value);
            out.printf("(%f %f %f %f)", (double)f[0], (double)f[1], (double)f[2], (double)f[3]);
            out.printf("(%f %f %f %f)", (double)f[4], (double)f[5], (double)f[6], (double)f[7]);
            out.printf("(%f %f %f %f)", (double)f[8], (double)f[9], (double)f[10], (double)f[11]);
            out.printf("(%f %f %f %f)", (double)f[12], (double)f[13], (double)f[14], (double)f[15]);
            break;
        }
        case hkClassMember::TYPE_TRANSFORM:
        {
            const float* f = static_cast<const float*>(value);
            out.printf("(%f %f %f)", (double)f[0], (double)f[1], (double)f[2]);
            out.printf("(%f %f %f)", (double)f[4], (double)f[5], (double)f[6]);
            out.printf("(%f %f %f)", (double)f[8], (double)f[9], (double)f[10]);
            out.printf("(%f %f %f)", (double)f[12], (double)f[13], (double)f[14]);
            break;
        }
        case hkClassMember::TYPE_POINTER:
        {
            hkString name = writer.addressToName(*static_cast<void* const*>(value));
            out.printf(name.cString());
            break;
        }
        default:
            break;
    }
}

// ). The array header (data, size) is passed in ebx. Havok 3.1 writes the elements of ARRAY / INPLACEARRAY /
// SIMPLEARRAY members here.
// Name src: TDU map.
// FUNCTION PC1.2.1 0x00941F30 XB1.2.1 0x8286C518 PC1.2 0x0079A2A0 PC1.1 0x00834E90 PC1.0 0x00834DD0 XB1.0 ?.
static void writeArray(hkArray<char>& indent, const hkClassMember& member, const void* data, hkOstream& out, hkXmlObjectWriter& objectWriter)
{
    const hkArray<char>* array = static_cast<const hkArray<char>*>(data);
    const int elementSize = member.getArrayMemberSize();
    const char* element = array->m_data;
    const hkClassMember::Type type = member.getArrayType();
    if (array->m_size == 0)
    {
        return;
    }
    adjustIndent(indent, 1);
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
        case hkClassMember::TYPE_POINTER:
        {
            int perLine = (type >= hkClassMember::TYPE_VECTOR4 && type <= hkClassMember::TYPE_TRANSFORM) ? 1 : 16;
            for (int i = 0; i < array->m_size; i++)
            {
                if (i % perLine == 0)
                {
                    out.printf("\n%s", indent.m_data);
                }
                else
                {
                    out << ' ';
                }
                writePodMember(type, element, out, objectWriter);
                element += elementSize;
            }
            break;
        }
        case hkClassMember::TYPE_ZERO:
            out.printf("<!-- zero array %s -->", member.getName());
            break;
        case hkClassMember::TYPE_STRUCT:
        {
            for (int i = 0; i < array->m_size; i++)
            {
                writeStruct(indent, member.getStructClass(), element, out, objectWriter);
                element += elementSize;
            }
            break;
        }
        case hkClassMember::TYPE_VARIANT:
        {
            for (int i = 0; i < array->m_size; i++)
            {
                hkString first = objectWriter.addressToName(*reinterpret_cast<void* const*>(element));
                hkString second = objectWriter.addressToName(*reinterpret_cast<void* const*>(element + 4));
                out.printf("(%s %s%s)", first.cString(), second.cString(), (i + 1 < array->m_size) ? " " : "");
                element += elementSize;
            }
            break;
        }
        default:
            break;
    }
    adjustIndent(indent, -1);
    out.printf("\n%s", indent.m_data);
}

// Strings, enums, pointers and the fundamental types each have their own case).
// Name src: TDU map.
// FUNCTION PC1.2.1 0x00942170 XB1.2.1 0x8286C790 PC1.2 0x0079A4E0 PC1.1 0x008350D0 PC1.0 0x00835010 XB1.0 ?.
void HK_CALL writeMember(hkArray<char>& indent, const hkClassMember& member, const void* data, hkOstream& out, hkXmlObjectWriter& objectWriter)
{
    const char* value = static_cast<const char*>(data) + member.getOffset();
    if (member.getType() == hkClassMember::TYPE_POINTER && member.getSubType() == hkClassMember::TYPE_CHAR && *reinterpret_cast<void* const*>(value) == 0)
    {
        out.printf("\n%s<!-- <hkparam name=\"%s\">(null)</hkparam> -->", indent.m_data, member.getName());
        return;
    }
    out.printf("\n%s<hkparam name=\"%s\"", indent.m_data, member.getName());
    switch (member.getType())
    {
        case hkClassMember::TYPE_ARRAY:
        case hkClassMember::TYPE_INPLACEARRAY:
        case hkClassMember::TYPE_SIMPLEARRAY:
            out.printf(" numelements=\"%i\"", *reinterpret_cast<const int*>(value + 4));
            break;
        case hkClassMember::TYPE_HOMOGENEOUSARRAY:
            out.printf(" numelements=\"%i\"", *reinterpret_cast<const int*>(value + 8));
            break;
        default:
            break;
    }
    out.printf(">");
    switch (member.getType())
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
        {
            int count = member.getCstyleArraySize();
            if (count == 0) count = 1;
            const int elementSize = member.getSizeInBytes() / count;
            const char* element = value;
            for (int i = 0; i < count; i++)
            {
                if (member.getType() == hkClassMember::TYPE_CHAR)
                {
                    out.printf("%c", *reinterpret_cast<const signed char*>(element));
                }
                else
                {
                    if (i != 0)
                    {
                        out.printf((i % 50 == 0) ? "\n" : " ");
                    }
                    writePodMember(member.getType(), element, out, objectWriter);
                }
                element += elementSize;
            }
            break;
        }
        case hkClassMember::TYPE_ZERO:
            out.printf("<!-- zero %s -->", member.getName());
            break;
        case hkClassMember::TYPE_POINTER:
        {
            int count = member.getCstyleArraySize();
            if (count == 0) count = 1;
            int i = 0;
            if (member.getSubType() == hkClassMember::TYPE_CHAR)
            {
                for (; i < count; i++)
                {
                    const char* string = reinterpret_cast<const char* const*>(value)[i];
                    if (string)
                    {
                        const char* run = string;
                        const char* current = string;
                        if (*run != 0)
                        {
                            do
                            {
                                switch (*current)
                                {
                                    case '"':
                                    case '&':
                                    case '\'':
                                    case '<':
                                    case '>':
                                    {
                                        out.write(const_cast<char*>(run), static_cast<int>(current - run));
                                        const char c = *current;
                                        run = current + 1;
                                        const char* escapes[6];
                                        escapes[0] = "<&lt;";
                                        escapes[1] = ">&gt;";
                                        escapes[2] = "&&amp;";
                                        escapes[3] = "\"&quot;";
                                        escapes[4] = "'&apos;";
                                        escapes[5] = 0;
                                        for (int k = 0; escapes[k]; k++)
                                        {
                                            if (escapes[k][0] == c)
                                            {
                                                const char* replacement = escapes[k] + 1;
                                                out.write(const_cast<char*>(replacement), hkString::strLen(replacement));
                                                break;
                                            }
                                        }
                                        break;
                                    }
                                    default:
                                        break;
                                }
                                current++;
                            }
                            while (*current);
                        }
                        out.write(const_cast<char*>(run), static_cast<int>(current - run));
                    }
                    else
                    {
                        out << "&#0;";
                    }
                }
            }
            else
            {
                for (; i < count; i++)
                {
                    void* pointer = reinterpret_cast<void* const*>(value)[i];
                    if (pointer)
                    {
                        hkString name = objectWriter.addressToName(pointer);
                        out.printf("%s%s", name.cString(), (i < count - 1) ? " " : "");
                    }
                    else
                    {
                        out << "null";
                    }
                }
            }
            break;
        }
        case hkClassMember::TYPE_FUNCTIONPOINTER:
        {
            int count = member.getCstyleArraySize();
            if (count == 0) count = 1;
            for (int i = 0; i < count; i++)
            {
                out << "&null;";
            }
            break;
        }
        case hkClassMember::TYPE_ARRAY:
        case hkClassMember::TYPE_INPLACEARRAY:
        case hkClassMember::TYPE_SIMPLEARRAY:
            writeArray(indent, member, value, out, objectWriter);
            break;
        case hkClassMember::TYPE_ENUM:
        {
            const hkClassEnum& enumType = member.getEnumType();
            const int enumValue = member.getEnumValue(value);
            const char* name = 0;
            if (enumType.getNameOfValue(enumValue, &name) == HK_SUCCESS)
            {
                out.printf(name);
            }
            else
            {
                out.printf("INVALID_VALUE_%i", enumValue);
            }
            break;
        }
        case hkClassMember::TYPE_STRUCT:
        {
            adjustIndent(indent, 1);
            const hkClass& klass = member.getStructClass();
            int count = member.getCstyleArraySize();
            if (count == 0) count = 1;
            const int objectSize = klass.getObjectSize();
            const char* object = value;
            for (int i = 0; i < count; i++)
            {
                writeStruct(indent, klass, object, out, objectWriter);
                object += objectSize;
            }
            adjustIndent(indent, -1);
            out << '\n' << indent.m_data;
            break;
        }
        case hkClassMember::TYPE_HOMOGENEOUSARRAY:
        {
            const hkClass* klass = *reinterpret_cast<const hkClass* const*>(value);
            adjustIndent(indent, 1);
            out.printf("\n%s<!-- Homogeneous Class -->", indent.m_data);
            hkStreamWriter* streamWriter = out.getStreamWriter();
            objectWriter.beginObject(streamWriter, klass->getName(), hkClassClass.getName());
            for (int i = 0; i < hkClassClass.getNumMembers(); i++)
            {
                writeMember(indent, hkClassClass.getMember(i), klass, out, objectWriter);
            }
            objectWriter.endObject(out.getStreamWriter());
            out.printf("\n%s<!-- Homogeneous Data -->", indent.m_data);
            const int objectSize = klass->getObjectSize();
            const char* object = *reinterpret_cast<const char* const*>(value + 4);
            for (int i = 0; i < *reinterpret_cast<const int*>(value + 8); i++)
            {
                writeStruct(indent, *klass, object, out, objectWriter);
                object += objectSize;
            }
            adjustIndent(indent, -1);
            break;
        }
        case hkClassMember::TYPE_VARIANT:
        {
            int count = member.getCstyleArraySize();
            if (count == 0) count = 1;
            for (int i = 0; i < count; i++)
            {
                const void* object = reinterpret_cast<const void* const*>(value)[i * 2];
                const void* klass = reinterpret_cast<const void* const*>(value)[i * 2 + 1];
                if (object && klass)
                {
                    hkString objectName = objectWriter.addressToName(object);
                    hkString className = objectWriter.addressToName(klass);
                    out.printf("(%s %s%s)", objectName.cString(), className.cString(), (i + 1 < count) ? " " : "");
                }
            }
            break;
        }
        default:
        {
            char buffer[512];
            hkOstream error(buffer, sizeof(buffer), true);
            error << "Unhandled member type found!";
            hkError::getInstance().message(hkError::MESSAGE_ERROR, 0x40a18b57, buffer, ".\\serialize\\xml\\hkXmlObjectWriter.cpp", 0x298);
            break;
        }
    }
    out.printf("</hkparam>");
}

// FUNCTION PC1.2.1 0x00942930 XB1.2.1 0x8286D050 PC1.2 0x0079ACA0 PC1.1 0x00835890 PC1.0 0x008357D0 XB1.0 ?.

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00941EC0 XB1.2.1 0x8286C478 PC1.2 0x0079A230 PC1.1 0x00834E20 PC1.0 0x00834D60 XB1.0 ?.
hkXmlObjectWriter::hkXmlObjectWriter()
{
    m_indent.pushBack(0);
    m_indent.popBack();
}

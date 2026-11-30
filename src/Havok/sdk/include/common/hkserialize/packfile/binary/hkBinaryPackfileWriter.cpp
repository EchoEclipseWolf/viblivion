// File src: TDU PDB (d:/eden-prog/games/testdrive/dev/libs/xenon/middleware/havok3.1.1/include/common/hkserialize/packfile/binary/hkbinarypackfilewriter.h).

#include <hkbase/class/hkClass.h>
#include <hkbase/debugutil/hkMonitorStream.h>
#include <hkbase/htl/hkPointerMap.h>
#include <hkbase/htl/hkStringMap.h>
#include <hkbase/memory/hkThreadMemory.h>
#include <hkbase/stream/hkStreamWriter.h>
#include <hkbase/stream/hkOArchive.h>
#include <hkbase/stream/impl/hkSubStreamWriter.h>
#include <hkbase/string/hkString.h>
#include <hkcollide/agent/hkCdBody.h>
#include <hkcollide/agent/hkCdBodyPairCollector.h>
#include <hkcollide/agent/hkCdPoint.h>
#include <hkcollide/agent/hkCdPointCollector.h>
#include <hkcollide/agent/hkContactMgr.h>
#include <hkcollide/agent/hkProcessCollisionInput.h>
#include <hkcollide/agent/hkProcessCollisionOutput.h>
#include <hkmath/linear/hkTransform.h>
#include <hkserialize/packfile/binary/hkBinaryPackfileWriter.h>
#include <hkserialize/packfile/binary/hkPackfileHeader.h>
#include <hkserialize/serialize/hkRelocationInfo.h>

namespace
{
    // Type location src: inferred.
    struct Location
    {
        int m_sectionIndex;
        int m_offset;
    };
}

struct hkBinaryPackfileWriter::SaveContext
{
    SaveContext(const hkPackfileWriter::Options& options);
    ~SaveContext();
    const hkPackfileWriter::Options& m_options;  // +0x0. Name src: FNV PDB
    hkArray<hkPackfileSectionHeader> m_sectionHeaders;  // +0x4. Name src: TH1 PDB
    hkArray<Location> m_locations;  // +0x10. Name src: TH1 PDB
    hkStreamWriter* m_stream;  // +0x1C. Name src: FNV PDB
    hkPlatformObjectWriter m_writer;  // +0x20. Name src: FNV PDB
    hkObjectArray< hkArray<hkRelocationInfo::Global> > m_globals;  // +0x30. Name src: inferred
    hkObjectArray< hkArray<hkRelocationInfo::Finish> > m_finishes;  // +0x3C. Name src: inferred
    hkBool m_endianSwapRequired;  // +0x48. Name src: TH1 PDB
};

extern const hkClass hkPackfileHeaderClass;
extern const hkClass hkPackfileSectionHeaderClass;
extern const hkClass hkClassClass;

// GLOBAL PC1.2.1 0x00B2FF04 XB1.2.1 ? PC1.2 0x00B25D14 PC1.1 0x00AE6E34 PC1.0 0x00AD1824 XB1.0 ?. Name src: OR PDB
const char* hkBinaryPackfileWriter::SECTION_TAG_CLASSNAMES = "__classnames__";
// GLOBAL PC1.2.1 0x00B2FF08 XB1.2.1 ? PC1.2 0x00B25D18 PC1.1 0x00AE6E38 PC1.0 0x00AD1828 XB1.0 ?. Name src: OR PDB
const char* hkBinaryPackfileWriter::SECTION_TAG_CLASS_INDEX = "__classindex__";
// GLOBAL PC1.2.1 0x00B2FF0C XB1.2.1 ? PC1.2 0x00B25D1C PC1.1 0x00AE6E3C PC1.0 0x00AD182C XB1.0 ?. Name src: OR PDB
const char* hkBinaryPackfileWriter::SECTION_TAG_DATA_INDEX = "__dataindex__";

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0090D7D0 XB1.2.1 0x8282FB28 PC1.2 0x00765A50 PC1.1 0x007FF710 PC1.0 0x007FF5C0 XB1.0 ?.
hkBinaryPackfileWriter::hkBinaryPackfileWriter()
{
	addSection(SECTION_TAG_CLASSNAMES);
	addSection(SECTION_TAG_CLASS_INDEX);
	addSection(SECTION_TAG_DATA_INDEX);
}

// FUNCTION PC1.2.1 0x0090D810 XB1.2.1 0x8282FB98 PC1.2 0x00765A90 PC1.1 0x007FF750 PC1.0 0x007FF600 XB1.0 ?.
// Emitted with the vtable from the constructor above.

static void saveFileHeader(hkPlatformObjectWriter& writer, hkStreamWriter* stream, const hkStructureLayout::LayoutRules& rules, hkUint32 userTag, int numSections);

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x0090EF80 XB1.2.1 0x828314C0 PC1.2 0x00767200 PC1.1 0x00800EB0 PC1.0 0x00800D20 XB1.0 ?.
hkResult hkBinaryPackfileWriter::save(hkStreamWriter* origStream, const Options& options)
{
	SaveContext context(options);
	hkSubStreamWriter subStream(origStream);
	context.m_stream = &subStream;
	fillSectionTags(context);
	saveFileHeader(context.m_writer, context.m_stream, options.m_layout.getRules(), options.m_userTag, context.m_sectionHeaders.getSize());
	hkStreamWriter& out = subStream;
	int sectionHeadersStart = out.tell();
	out.seek(context.m_sectionHeaders.getSize() * sizeof(hkPackfileSectionHeader), hkStreamWriter::STREAM_CUR);
	writeAllObjects(context);
	int endOfFile = out.tell();
	doDeferredWrites(context, sectionHeadersStart);
	out.seek(endOfFile, hkStreamWriter::STREAM_SET);
	return HK_SUCCESS;
}

// FUNCTION PC1.2.1 0x0090D960 XB1.2.1 0x8282FF38 PC1.2 0x00765BE0 PC1.1 0x007FF890 PC1.0 0x007FF700 XB1.0 ?.
// Name src: TDU PDB.
hkBinaryPackfileWriter::SaveContext::SaveContext(const hkPackfileWriter::Options& options)
	: m_options(options), m_writer(options.m_layout)
{
	m_endianSwapRequired = hkStructureLayout::HostLayoutRules.m_littleEndian != options.m_layout.getRules().m_littleEndian;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0090DB10 XB1.2.1 0x82830078 PC1.2 0x00765D90 PC1.1 0x007FFA40 PC1.0 0x007FF8B0 XB1.0 ?.
hkBinaryPackfileWriter::SaveContext::~SaveContext()
{
}

// Name src: TDU PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x0090D9C0 XB1.2.1 0x8282FFC8 PC1.2 0x00765C40 PC1.1 0x007FF8F0 PC1.0 0x007FF760 XB1.0 ?.
void hkBinaryPackfileWriter::fillSectionTags(SaveContext& context)
{
	hkArray<hkPackfileSectionHeader>& sections = context.m_sectionHeaders;
	int numSections = m_knownSections.getSize();
	sections.setSize(numSections);
	hkString::memSet(sections.begin(), -1, numSections * sizeof(hkPackfileSectionHeader));
	for (int i = 0; i < m_knownSections.getSize(); ++i)
	{
		hkString::strNcpy(sections[i].m_sectionTag, m_knownSections[i], sizeof(sections[i].m_sectionTag));
	}
}

// File-local in the 3.1 hkBinaryPackfileWriter.cpp; The writer travels in esi (static custom convention, single
// caller below).
// Name src: TDU map.
// FUNCTION PC1.2.1 0x0090DA40 XB1.2.1 0x8282FAD8 PC1.2 0x00765CC0 PC1.1 0x007FF970 PC1.0 0x007FF7E0 XB1.0 ?.
static void saveFileHeader(hkPlatformObjectWriter& writer, hkStreamWriter* stream, const hkStructureLayout::LayoutRules& rules, hkUint32 userTag, int numSections)
{
	hkPackfileHeader header;
	hkString::memSet(&header, -1, sizeof(header));
	header.m_magic[0] = 0x57e0e057;
	header.m_magic[1] = 0x10c0c010;
	header.m_userTag = userTag;
	header.m_fileVersion = 2;
	hkString::memCpy(header.m_layoutRules, &rules, 4);
	header.m_numSections = numSections;
	hkString::memSet(header.m_pad, -1, sizeof(header.m_pad));
	hkRelocationInfo reloc;
	writer.writeObject(stream, &header, hkPackfileHeaderClass, reloc);
}

// Name & args & locals src: TH1 PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
static void padUp(hkStreamWriter* w, int pad)
{
	const int pos = w->tell();
	hkInplaceArray<char, 32> buf;
	buf.setSize(pad, static_cast<char>(-1));
	const int misalign = pos & (pad - 1);
	if (misalign)
	{
		w->write(buf.begin(), pad - misalign);
	}
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x0090DC60 XB1.2.1 0x828302F0 PC1.2 0x00765EE0 PC1.1 0x007FFB90 PC1.0 0x007FFA00 XB1.0 ?.
void hkBinaryPackfileWriter::writeAllObjects(SaveContext& context)
{

	// section 0: the finish function names, each remembered by its offset in the section
	hkPackfileSectionHeader* namesSection = &context.m_sectionHeaders[0];
	namesSection->m_absoluteDataStart = context.m_stream->tell();
	for (Dummy* it = m_finishObjectNames.getIterator(); m_finishObjectNames.isValid(it); it = m_finishObjectNames.getNext(it))
	{
		m_finishObjectNames.setValue(it, context.m_stream->tell() - namesSection->m_absoluteDataStart);
		const char* name = m_finishObjectNames.getKey(it);
		context.m_stream->write(name, hkString::strLen(name) + 1);
	}
	padUp(context.m_stream, 16);
	namesSection->m_endOffset = namesSection->m_externalFixupsOffset = namesSection->m_virtualFixupsOffset = namesSection->m_globalFixupsOffset = namesSection->m_localFixupsOffset = context.m_stream->tell() - namesSection->m_absoluteDataStart;

	// context.m_sectionHeaders 1 and 2: the class index and the data index, only reserved here (doDeferredWrites fills them)
	const bool writeMetaInfo = context.m_options.m_writeMetaInfo;
	hkPackfileSectionHeader* classIndexSection = &context.m_sectionHeaders[1];
	classIndexSection->m_absoluteDataStart = context.m_stream->tell();
	context.m_stream->seek(writeMetaInfo ? m_numClassInstances * 8 : 0, hkStreamWriter::STREAM_CUR);
	padUp(context.m_stream, 16);
	classIndexSection->m_endOffset = classIndexSection->m_externalFixupsOffset = classIndexSection->m_virtualFixupsOffset = classIndexSection->m_globalFixupsOffset = classIndexSection->m_localFixupsOffset = context.m_stream->tell() - classIndexSection->m_absoluteDataStart;

	hkPackfileSectionHeader* dataIndexSection = &context.m_sectionHeaders[2];
	dataIndexSection->m_absoluteDataStart = context.m_stream->tell();
	context.m_stream->seek(writeMetaInfo ? m_numDataInstances * 12 : 0, hkStreamWriter::STREAM_CUR);
	padUp(context.m_stream, 16);
	dataIndexSection->m_endOffset = dataIndexSection->m_externalFixupsOffset = dataIndexSection->m_virtualFixupsOffset = dataIndexSection->m_globalFixupsOffset = dataIndexSection->m_localFixupsOffset = context.m_stream->tell() - dataIndexSection->m_absoluteDataStart;

	const int numPendingWrites = m_pendingWrites.getSize();
	context.m_locations.setSize(numPendingWrites);
	context.m_globals.setSize(context.m_sectionHeaders.getSize());
	context.m_finishes.setSize(context.m_sectionHeaders.getSize());

	const int typesSectionIndex = sectionTagToIndex(SECTION_TAG_TYPES);
	for (int i = 3; i < context.m_sectionHeaders.getSize(); i++)
	{
		hkPackfileSectionHeader& section = context.m_sectionHeaders[i];
		section.m_absoluteDataStart = context.m_stream->tell();
		hkRelocationInfo fixups;
		if (!context.m_options.m_writeMetaInfo && i == typesSectionIndex)
		{
			// the type information is not saved without meta info: the objects of this section are unreachable
			for (int j = 0; j < m_pendingWrites.getSize(); j++)
			{
				if (m_pendingWrites[j].m_sectionIndex == typesSectionIndex)
				{
					context.m_locations[j].m_sectionIndex = -1;
					context.m_locations[j].m_offset = -1;
				}
			}
		}
		else
		{
			for (int j = 0; j < m_pendingWrites.getSize(); j++)
			{
				PendingWrite& pw = m_pendingWrites[j];
				if (pw.m_sectionIndex == i)
				{
					const void* pointer = pw.m_pointer;
					const hkClass* klass = pw.m_klass;
					context.m_locations[j].m_sectionIndex = i;
					context.m_locations[j].m_offset = context.m_stream->tell() - section.m_absoluteDataStart;
					if (klass)
					{
						context.m_writer.writeObject(context.m_stream, pointer, *klass, fixups);
					}
					else
					{
						context.m_stream->write(pw.m_pointer, pw.m_dataSize);
					}
				}
			}
		}
		for (int k = 0; k < fixups.m_local.getSize(); k++)
		{
			fixups.m_local[k].m_fromOffset -= section.m_absoluteDataStart;
			fixups.m_local[k].m_toOffset -= section.m_absoluteDataStart;
		}
		section.m_localFixupsOffset = context.m_stream->tell() - section.m_absoluteDataStart;
		{
			hkOArchive oa(context.m_stream, context.m_endianSwapRequired);
			oa.writeArrayGeneric(fixups.m_local.begin(), sizeof(hkInt32), fixups.m_local.getSize() * 2);
		}
		padUp(context.m_stream, 16);
		section.m_globalFixupsOffset = context.m_stream->tell() - section.m_absoluteDataStart;
		context.m_stream->seek(fixups.m_global.getSize() * sizeof(hkRelocationInfo::Global), hkStreamWriter::STREAM_CUR);
		context.m_globals[i].swap(fixups.m_global);
		padUp(context.m_stream, 16);
		section.m_virtualFixupsOffset = context.m_stream->tell() - section.m_absoluteDataStart;
		context.m_stream->seek(fixups.m_finish.getSize() * sizeof(hkRelocationInfo::Global), hkStreamWriter::STREAM_CUR);
		context.m_finishes[i].swap(fixups.m_finish);
		padUp(context.m_stream, 16);
		section.m_endOffset = context.m_stream->tell() - section.m_absoluteDataStart;
	}
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x0090E860 XB1.2.1 0x82830D18 PC1.2 0x00766AE0 PC1.1 0x00800790 PC1.0 0x00800600 XB1.0 ?.
void hkBinaryPackfileWriter::doDeferredWrites(SaveContext& context, int sectionHeadersStart)
{
	hkOArchive archive(context.m_stream, context.m_endianSwapRequired);
	if (context.m_options.m_writeMetaInfo)
	{
		// class index: where every class description was written, and the index of each class
		hkArray<hkUint32> classIndex;
		hkPointerMap<const void*, int> classToIndex;
		classIndex.reserve(m_numClassInstances * 2);
		for (int i = 0; i < m_pendingWrites.getSize(); i++)
		{
			if (m_pendingWrites[i].m_klass == &hkClassClass)
			{
				classToIndex.insert(m_pendingWrites[i].m_pointer, classIndex.getSize() / 2);
				classIndex.pushBackUnchecked(context.m_locations[i].m_sectionIndex);
				classIndex.pushBackUnchecked(context.m_locations[i].m_offset);
			}
		}
		archive.getStreamWriter()->seek(context.m_sectionHeaders[1].m_absoluteDataStart, hkStreamWriter::STREAM_SET);
		archive.writeArray32u(classIndex.begin(), classIndex.getSize());
		padUp(archive.getStreamWriter(), 16);

		// data index: location and class of every other object
		hkArray<hkUint32> dataIndex;
		dataIndex.reserve(m_numDataInstances * 3);
		for (int i = 0; i < m_pendingWrites.getSize(); i++)
		{
			if (m_pendingWrites[i].m_klass != &hkClassClass)
			{
				dataIndex.pushBackUnchecked(context.m_locations[i].m_sectionIndex);
				dataIndex.pushBackUnchecked(context.m_locations[i].m_offset);
				dataIndex.pushBackUnchecked(classToIndex.getWithDefault(m_pendingWrites[i].m_klass, -1));
			}
		}
		archive.writeArray32u(dataIndex.begin(), dataIndex.getSize());
		padUp(archive.getStreamWriter(), 16);
	}

	// the fixups that needed all object locations: globals (pointers to other objects) and finish functions
	for (int i = 0; i < context.m_sectionHeaders.getSize(); i++)
	{
		hkPackfileSectionHeader* section = &context.m_sectionHeaders[i];
		{
			hkArray<hkUint32> globalData;
			hkArray<hkRelocationInfo::Global>& globals = context.m_globals[i];
			globalData.setSize(globals.getSize() * 3, -1);
			int numWritten = 0;
			for (int k = 0; k < globals.getSize(); k++)
			{
				const int target = m_knownObjects.getWithDefault(globals[k].m_toAddress, -2);
				if (target >= 0 && context.m_locations[target].m_sectionIndex >= 0)
				{
					globalData[numWritten * 3] = globals[k].m_fromOffset - section->m_absoluteDataStart;
					globalData[numWritten * 3 + 1] = context.m_locations[target].m_sectionIndex;
					globalData[numWritten * 3 + 2] = context.m_locations[target].m_offset;
					numWritten++;
				}
			}
			context.m_stream->seek(section->m_globalFixupsOffset + section->m_absoluteDataStart, hkStreamWriter::STREAM_SET);
			archive.writeArray32u(globalData.begin(), globalData.getSize());
		}

		section = &context.m_sectionHeaders[i];
		hkArray<hkRelocationInfo::Finish>& finishes = context.m_finishes[i];
		hkArray<hkUint32> finishData;
		finishData.setSize(finishes.getSize() * 3);
		for (int k = 0; k < finishes.getSize(); k++)
		{
			finishData[k * 3] = finishes[k].m_fromOffset - section->m_absoluteDataStart;
			finishData[k * 3 + 1] = 0;
			finishData[k * 3 + 2] = m_finishObjectNames.getWithDefault(const_cast<char*>(finishes[k].m_className), -1);
		}
		context.m_stream->seek(section->m_virtualFixupsOffset + section->m_absoluteDataStart, hkStreamWriter::STREAM_SET);
		archive.writeArray32u(finishData.begin(), finishData.getSize());
	}

	// the section headers and the pointers to the contents in the file header
	context.m_stream->seek(sectionHeadersStart, hkStreamWriter::STREAM_SET);
	for (int i = 0; i < context.m_sectionHeaders.getSize(); i++)
	{
		hkRelocationInfo dummyReloc;
		context.m_writer.writeObject(context.m_stream, &context.m_sectionHeaders[i], hkPackfileSectionHeaderClass, dummyReloc);
	}
	context.m_stream->seek(0x18, hkStreamWriter::STREAM_SET);
	hkStructureLayout layout = context.m_writer.getLayout();
	const hkBool byteSwap = layout.getRules().m_littleEndian != hkStructureLayout::HostLayoutRules.m_littleEndian;
	hkOArchive headerArchive(context.m_stream, byteSwap);
	headerArchive.write32(context.m_locations[m_contentsPtrPWIndex].m_sectionIndex);
	headerArchive.write32(context.m_locations[m_contentsPtrPWIndex].m_offset);
	headerArchive.write32(context.m_locations[m_contentsClassPWIndex].m_sectionIndex);
	headerArchive.write32(context.m_locations[m_contentsClassPWIndex].m_offset);
}

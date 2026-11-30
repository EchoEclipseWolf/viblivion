// File src: TDU PDB (d:/eden-prog/games/testdrive/dev/libs/xenon/middleware/havok3.1.1/include/common/hkserialize/packfile/xml/hkxmlpackfilewriter.h).

#include <hkbase/class/hkClass.h>
#include <hkbase/stream/hkOstream.h>
#include <hkserialize/packfile/xml/hkXmlPackfileWriter.h>
#include <hkserialize/serialize/hkRelocationInfo.h>
#include <hkserialize/serialize/xml/hkXmlObjectWriter.h>


// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0090D430 XB1.2.1 0x8282F688 PC1.2 0x007656E0 PC1.1 0x007FF3A0 PC1.0 0x007FF250 XB1.0 ?.
hkXmlPackfileWriter::hkXmlPackfileWriter()
{
	addSection(SECTION_TAG_TYPES);
}

// FUNCTION PC1.2.1 0x0090D450 XB1.2.1 0x8282F6D8 PC1.2 0x007994D0 PC1.1 0x008340C0 PC1.0 0x00834000 XB1.0 ?.
// Emitted with the vtable from the constructor above.

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0090D4D0 XB1.2.1 0x8282F7B8 PC1.2 0x00765750 PC1.1 0x007FF410 PC1.0 0x007FF2C0 XB1.0 ?.
/* Writes every pending object as an XML <hksection>. Objects without a section (index -1) and, unless metadata is wanted, the
   class objects of the __types__ section are registered by address so references to them print as names. */
hkResult hkXmlPackfileWriter::save(hkStreamWriter* stream, const hkPackfileWriter::Options& options)
{
	hkXmlObjectWriter writer;
	const int typesSection = sectionTagToIndex(SECTION_TAG_TYPES);
	for (Dummy* it = m_knownObjects.getIterator(); m_knownObjects.isValid(it); it = m_knownObjects.getNext(it))
	{
		if (m_knownObjects.getValue(it) == -1)
		{
			writer.ignoreObject(m_knownObjects.getKey(it));
		}
	}
	if (!options.m_writeMetaInfo)
	{
		for (int i = 0; i < m_pendingWrites.getSize(); i++)
		{
			const PendingWrite& pw = m_pendingWrites[i];
			if (pw.m_sectionIndex == typesSection)
			{
				writer.ignoreObject(pw.m_origPointer);
			}
		}
	}
	hkRelocationInfo reloc;
	hkOstream os(stream);
	os.printf("<?xml version=\"1.0\" encoding=\"utf-8\"?>\n<hkpackfile classversion=\"2\">\n");
	writer.adjustIndent(1);
	for (int sectionIndex = 0; sectionIndex < m_knownSections.getSize(); sectionIndex++)
	{
		if (options.m_writeMetaInfo || sectionIndex != typesSection)
		{
			os.printf("\n\t<hksection name=\"%s\">\n", m_knownSections[sectionIndex]);
			writer.adjustIndent(1);
			for (int i = 0; i < m_pendingWrites.getSize(); i++)
			{
				const PendingWrite& pw = m_pendingWrites[i];
				if (pw.m_sectionIndex == sectionIndex)
				{
					hkString name = writer.addressToName(pw.m_origPointer);
					writer.beginObject(stream, name.cString(), pw.m_klass->getName());
					writer.writeObject(stream, pw.m_pointer, *pw.m_klass, reloc);
					writer.endObject(stream);
					os.printf("\n");
					reloc.m_local.clear();
					reloc.m_global.clear();
					reloc.m_finish.clear();
					reloc.m_imports.clear();
				}
			}
			writer.adjustIndent(-1);
			os.printf("\n\t</hksection>");
		}
	}
	writer.adjustIndent(-1);
	os.printf("\n\n</hkpackfile>\n");
	return HK_SUCCESS;
}

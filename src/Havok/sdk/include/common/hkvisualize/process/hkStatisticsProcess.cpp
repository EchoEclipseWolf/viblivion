// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkvisualize/hkStatisticsProcess.obj).

#include <hkbase/debugutil/hkMonitorStream.h>
#include <hkbase/htl/hkPointerMap.h>
#include <hkbase/monitor/hkMonitorStreamAnalyzer.h>
#include <hkbase/stopwatch/hkStopwatch.h>
#include <hkbase/stream/impl/hkArrayStreamWriter.h>
#include <hkserialize/util/hkStructureLayout.h>
#include <hkvisualize/hkDebugDisplayHandler.h>
#include <hkvisualize/hkProcessFactory.h>
#include <hkvisualize/process/hkStatisticsProcess.h>
#include <hkvisualize/serialize/hkDisplaySerializeOStream.h>
#include <hkvisualize/serialize/hkObjectSerialize.h>
#include <new>

/* the string-map record serialised with the monitor dump (Name src: Havok 5.1; no 3.1 header in the tree) */
// Type location src: inferred.
struct hkMonitorStreamStringMap
{
	// Type location src: inferred.
	struct StringMap
	{
		hkUint64 m_id;  // Name src: FNV PDB
		const char* m_string;  // Name src: FNV PDB
	};
	hkArray<StringMap> m_map;  // Name src: FNV PDB
};
extern const hkClass hkMonitorStreamStringMapClass;  // 0x00BA99D4

extern const hkClass hkMonitorStreamFrameInfoClass;  // 0x00BA99F8

// Args & locals src: FNV PDB.
// FUNCTION PC1.2.1 0x00946D90 XB1.2.1 0x82872958 PC1.2 0x0079F140 PC1.1 0x00839D50 PC1.0 0x00839C50 XB1.0 ?.
hkStatisticsProcess::hkStatisticsProcess(const hkArray<hkProcessContext*>& contexts)
: hkProcess(true)
{
	hkMonitorStreamFrameInfo frameInfo;
	frameInfo.m_heading = HK_NULL;
	frameInfo.m_absoluteTimeCounter = hkMonitorStreamFrameInfo::ABSOLUTE_TIME_TIMER_0;
	frameInfo.m_indexOfTimer0 = 0;
	frameInfo.m_indexOfTimer1 = 1;
	frameInfo.m_timerFactor0 = 1e3f / float(hkStopwatch::getTicksPerSecond());
	frameInfo.m_timerFactor1 = 1.0f;
	{
		hkArray<hkObjectSerialize::GlobalFixup> globalFixups;
		hkArrayStreamWriter infoWriter(&m_infoBuffer, hkArrayStreamWriter::ARRAY_BORROW);
		hkObjectSerialize::writeObject(&infoWriter, hkStructureLayout::MsvcWin32LayoutRules, 1, &frameInfo, hkMonitorStreamFrameInfoClass, globalFixups);
	}
	m_contexts = contexts;
}

// Name src: TDU PDB.
// FUNCTION PC1.2.1 0x00946CB0 XB1.2.1 0x82872830 PC1.2 0x0079F060 PC1.1 0x00839C70 PC1.0 0x00839B70 XB1.0 ?.
hkStatisticsProcess::~hkStatisticsProcess()
{
}

// GLOBAL PC1.2.1 0x00BA9504 XB1.2.1 0x82AED9AC PC1.2 0x00B9DF04 PC1.1 0x00B6876C PC1.0 0x00B4EAEC XB1.0 ?. Name src: OR PDB
int hkStatisticsProcess::m_tag;

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00946D70 XB1.2.1 0x82872940 PC1.2 0x0079F120 PC1.1 0x00839D30 PC1.0 0x00839C30 XB1.0 ?.
int hkStatisticsProcess::getProcessTag()
{
	return m_tag;
}

// FUNCTION PC1.2.1 0x00946F80 XB1.2.1 0x82872B68 PC1.2 0x0079F330 PC1.1 0x00839F40 PC1.0 0x00839E40 XB1.0 ?.
// FUNCTION PC1.2.1 0x00946D80 XB1.2.1 0x82872950 PC1.2 0x0079F130 PC1.1 0x00839D40 PC1.0 0x00839C40 XB1.0 ?.

// Name src: TDU PDB; body after the 5.1 donor hkStatisticsProcess::step. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x00946FB0 XB1.2.1 0x82872BD0 PC1.2 0x0079F360 PC1.1 0x00839F70 PC1.0 0x00839E70 XB1.0 ?.
// Sends one STATISTICS_DUMP packet (command 0x0a): frame info, string map, then the raw monitor stream(s) of the first context that has any.
void hkStatisticsProcess::step(float frameTimeInMs)
{
	if (!m_outStream)
	{
		return;
	}

	hkArray<hkObjectSerialize::GlobalFixup> globalFixups;
	hkArray<const char*> starts;
	hkArray<const char*> ends;
	for (int ci = 0; ci < m_contexts.getSize(); ci++)
	{
		if (m_contexts[ci]->m_monitorStreamBegins.getSize() > 0)
		{
			starts = reinterpret_cast<const hkArray<const char*>&>(m_contexts[ci]->m_monitorStreamBegins);
			ends = reinterpret_cast<const hkArray<const char*>&>(m_contexts[ci]->m_monitorStreamEnds);
			break;
		}
	}

	if (starts.getSize() == 0)
	{
		const char* monStreamBegin = hkMonitorStream::begin();
		const char* monStreamEnd = hkMonitorStream::end();
		starts.pushBack(monStreamBegin);
		ends.pushBack(monStreamEnd);
	}

	m_strBuffer.setSize(0);
	int totalMonLen = 0;
	{
		hkPointerMap<void*, char*> strPtrMap;
		hkMonitorStreamStringMap strMap;
		for (int ms = 0; ms < starts.getSize(); ms++)
		{
			hkMonitorStreamAnalyzer::extractStringMap(starts[ms], ends[ms], strPtrMap);
			totalMonLen += static_cast<int>(ends[ms] - starts[ms]);
		}
		for (Dummy* itr = strPtrMap.getIterator(); strPtrMap.isValid(itr); itr = strPtrMap.getNext(itr))
		{
			hkMonitorStreamStringMap::StringMap& newEntry = strMap.m_map.expandOne();
			newEntry.m_id = reinterpret_cast<hkLong>(strPtrMap.getKey(itr));
			newEntry.m_string = strPtrMap.getValue(itr);
		}
		hkArrayStreamWriter strWriter(&m_strBuffer, hkArrayStreamWriter::ARRAY_BORROW);
		hkObjectSerialize::writeObject(&strWriter, hkStructureLayout::MsvcWin32LayoutRules, 1, &strMap, hkMonitorStreamStringMapClass, globalFixups);
	}

	if (totalMonLen < 1)
	{
		return;
	}

	const int numStreams = starts.getSize();
	const int infoBufSize = m_infoBuffer.getSize();
	const int strBufSize = m_strBuffer.getSize();
	const int packetSize = 1 + (totalMonLen + 4 * numStreams + 4) + (strBufSize + 4) + (infoBufSize + 4);

	m_outStream->write32(packetSize);
	m_outStream->write8u(0x0a);
	m_outStream->write32(infoBufSize);
	if (infoBufSize > 0)
	{
		m_outStream->writeRaw(m_infoBuffer.begin(), infoBufSize);
	}
	m_outStream->write32(strBufSize);
	if (strBufSize > 0)
	{
		m_outStream->writeRaw(m_strBuffer.begin(), strBufSize);
	}
	m_outStream->write32(numStreams);
	for (int si = 0; si < numStreams; si++)
	{
		const int monLen = static_cast<int>(ends[si] - starts[si]);
		m_outStream->write32(monLen);
		if (monLen > 0)
		{
			m_outStream->writeRaw(starts[si], monLen);
		}
	}
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x00947600 XB1.2.1 0x828731B0 PC1.2 0x0079F9B0 PC1.1 0x0083A5C0 PC1.0 0x0083A4C0 XB1.0 ?.
hkProcess* hkStatisticsProcess::create(const hkArray<hkProcessContext*>& contexts)
{
	return new hkStatisticsProcess(contexts);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00947630 XB1.2.1 0x82873218 PC1.2 0x0079F9E0 PC1.1 0x0083A5F0 PC1.0 0x0083A4F0 XB1.0 ?.
void hkStatisticsProcess::registerProcess()
{
	m_tag = hkProcessFactory::getInstance().registerProcess(getName(), create);
}

// FUNCTION PC1.2.1 0x00947650 XB1.2.1 ? PC1.2 0x0079FA00 PC1.1 0x0083A610 PC1.0 0x0083A510 XB1.0 ?.

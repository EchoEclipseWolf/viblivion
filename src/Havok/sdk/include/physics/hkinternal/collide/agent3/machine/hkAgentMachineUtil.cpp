// File src: TDU PDB (/build/code/hkxbox360_physicsonly/obj/xenon-net_7-1/havok_2_client/release/hkinternal/hkAgentMachineUtil.obj).

#include <hkbase/debugutil/hkStatisticsCollector.h>
#include <hkinternal/collide/agent3/hkAgent3.h>
#include <hkinternal/collide/agent3/machine/1n/hkAgent1nTrack.h>
#include <hkinternal/collide/agent3/machine/hkAgentMachineUtil.h>
#include <hkinternal/collide/agent3/machine/nn/hkAgentNnTrack.h>

// Name src: TDU PDB. Walks the sectors until the STREAM_END entry.
// FUNCTION PC1.2.1 0x00925E30 XB1.2.1 0x8284D598 PC1.2 0x0077E130 PC1.1 0x0081DB30 PC1.0 0x0081DAC0 XB1.0 ?.
// Walks the sectors until the STREAM_END entry.
void HK_CALL hkAgentMachineUtil::calc1nStatistics(const hkAgent1nTrack& track, hkStatisticsCollector* collector)
{
	int sectorIndex = 0;
	for (;;)
	{
		hkAgent1nSector* sector = track[sectorIndex];
		hkAgentEntry* entry = reinterpret_cast<hkAgentEntry*>(sector->getBegin());
		hkAgentEntry* end = reinterpret_cast<hkAgentEntry*>(sector->getEnd());
		collector->addChunk("Sector", hkStatisticsCollector::MEMORY_RUNTIME, sector, sector->m_bytesAllocated + 0x10, sizeof(hkAgent1nSector));
		sectorIndex++;
		do
		{
			switch (entry->m_streamCommand)
			{
			case hkAgent3::STREAM_END:
				return;
			case hkAgent3::STREAM_CALL_AGENT:
				collector->addChildObject("Agent", hkStatisticsCollector::MEMORY_RUNTIME, reinterpret_cast<const hkReferencedObject*>(entry->m_userData));
				entry = reinterpret_cast<hkAgentEntry*>(reinterpret_cast<char*>(entry) + entry->m_size);
				break;
			case hkAgent3::STREAM_NULL:
			case hkAgent3::STREAM_CALL:
			case hkAgent3::STREAM_CALL_FLIPPED:
			case hkAgent3::STREAM_CALL_WITH_TIM:
			case hkAgent3::STREAM_CALL_WITH_TIM_FLIPPED:
				entry = reinterpret_cast<hkAgentEntry*>(reinterpret_cast<char*>(entry) + entry->m_size);
				break;
			}
		} while (entry < end);
	}
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00925ED0 XB1.2.1 0x8284D658 PC1.2 0x0077E1D0 PC1.1 0x0081DBD0 PC1.0 0x0081DB60 XB1.0 ?.
void HK_CALL hkAgentMachineUtil::calcNnStatistics(const hkAgentNnTrack& track, hkStatisticsCollector* collector)
{
	int sectorIndex = 0;
	for (; sectorIndex < track.m_sectors.getSize() - 1; ++sectorIndex)
		collector->addChunk("Sector", hkStatisticsCollector::MEMORY_RUNTIME, track.m_sectors[sectorIndex], track.m_sectorSize, track.m_sectorSize);
	if (sectorIndex < track.m_sectors.getSize())
		collector->addChunk("Sector", hkStatisticsCollector::MEMORY_RUNTIME, track.m_sectors[sectorIndex], track.m_bytesUsedInLastSector, track.m_sectorSize);

	sectorIndex = 0;
	if (track.m_sectors.getSize() > 0) do
	{
		char* current = track.m_sectors[sectorIndex]->m_data;
		++sectorIndex;
		char* end;
		if (sectorIndex == track.m_sectors.getSize())
			end = current + track.m_bytesUsedInLastSector;
		else
			end = current + track.m_sectorSize;
		while (current < end)
		{
			hkAgentNnEntry* entry = reinterpret_cast<hkAgentNnEntry*>(current);
			switch (entry->m_streamCommand)
			{
			case 6:
				collector->addChildObject("Agent", hkStatisticsCollector::MEMORY_RUNTIME, reinterpret_cast<const hkReferencedObject*>(entry->m_userData));
			case 2:
			case 4:
				collector->addChildObject("ContactMgr", hkStatisticsCollector::MEMORY_RUNTIME, reinterpret_cast<const hkReferencedObject*>(entry->m_contactMgr));
				break;
			}
			current += entry->m_size;
		}
	} while (sectorIndex < track.m_sectors.getSize());
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00925FB0 XB1.2.1 0x8284D7E0 PC1.2 0x0077E2B0 PC1.1 0x0081DCB0 PC1.0 0x0081DC40 XB1.0 ?.
void HK_CALL hkAgentMachineUtil::calcNnStatisticsContactMgrsOnly(const hkAgentNnTrack& track, hkStatisticsCollector* collector)
{
	int sectorIndex = 0;
	while (sectorIndex < track.m_sectors.getSize())
	{
		char* current = track.m_sectors[sectorIndex]->m_data;
		++sectorIndex;
		char* end;
		if (sectorIndex == track.m_sectors.getSize())
			end = current + track.m_bytesUsedInLastSector;
		else
			end = current + track.m_sectorSize;
		for (; current < end; current += reinterpret_cast<hkAgentNnEntry*>(current)->m_size)
		{
			hkAgentNnEntry* entry = reinterpret_cast<hkAgentNnEntry*>(current);
			switch (entry->m_streamCommand)
			{
			case 2:
			case 4:
			case 6:
				collector->addChildObject("ContactMgr", hkStatisticsCollector::MEMORY_RUNTIME, reinterpret_cast<const hkReferencedObject*>(entry->m_contactMgr));
				break;
			}
		}
	}
}
